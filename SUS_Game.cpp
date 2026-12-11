#include "SUS_Game.h"
#include <algorithm>
#include <cctype>
#include <iostream>
#include <limits>

SUSBoard::SUSBoard() : bgf::Board<char>(3, 3, BLANK)
{
}

// Count total S-U-S sequences on the board
int SUSBoard::count_total_sus() const
{
    int total = 0;

    for (int i = 0; i < 3; ++i)
    {
        if (board[i][0] == 'S' && board[i][1] == 'U' && board[i][2] == 'S')
            total++;

        if (board[0][i] == 'S' && board[1][i] == 'U' && board[2][i] == 'S')
            total++;
    }

    if (board[0][0] == 'S' && board[1][1] == 'U' && board[2][2] == 'S')
        total++;

    if (board[0][2] == 'S' && board[1][1] == 'U' && board[2][0] == 'S')
        total++;

    return total;
}

// Update board and add newly formed SUS points
bool SUSBoard::update_board(const bgf::Move<char>& move)
{
    int x = move.get_x();
    int y = move.get_y();
    char sym = static_cast<char>(std::toupper(move.get_symbol()));

    if (!in_bounds(x, y) || board[x][y] != BLANK || (sym != 'S' && sym != 'U'))
    {
        return false;
    }

    int before = count_total_sus();
    board[x][y] = sym;
    n_moves++;
    int after = count_total_sus();

    int gained = after - before;
    if (sym == 'S')
        scoreS += gained;
    else
        scoreU += gained;

    return true;
}

bool SUSBoard::is_win(const bgf::Player<char>& player) const
{
    if (n_moves < 9)
        return false;

    return (player.get_symbol() == 'S')
        ? (scoreS > scoreU)
        : (scoreU > scoreS);
}

bool SUSBoard::is_lose(const bgf::Player<char>& player) const
{
    if (n_moves < 9)
        return false;

    return (player.get_symbol() == 'S')
        ? (scoreS < scoreU)
        : (scoreU < scoreS);
}

bool SUSBoard::is_draw(const bgf::Player<char>& player) const
{
    return n_moves == 9 && scoreS == scoreU;
}

std::unique_ptr<bgf::Board<char>> SUSBoard::clone() const
{
    return std::make_unique<SUSBoard>(*this);
}

std::vector<bgf::Move<char>> SUSBoard::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;
    moves.reserve(9 - n_moves); // total moves = 9

    for (int i = 0; i < rows; ++i)
    {
        for (int j = 0; j < columns; ++j)
        {
            if (board[i][j] == BLANK)
            {
                moves.emplace_back(i, j, symbol);
            }
        }
    }

    return moves;
}

// Smart AI
SUSSmartPlayer::SUSSmartPlayer(std::string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI)
{
}

int SUSSmartPlayer::minimax(
    SUSBoard& sim_board,
    char current_symbol,
    bool is_maximizing) const
{
    auto moves = sim_board.get_valid_moves(current_symbol);

    // Terminal state: maximize score difference
    if (moves.empty())
    {
        int my_score = (symbol == 'S') ? sim_board.get_score_s() : sim_board.get_score_u();
        int opp_score = (symbol == 'S') ? sim_board.get_score_u() : sim_board.get_score_s();
        return my_score - opp_score;
    }

    char next_symbol = (current_symbol == 'S') ? 'U' : 'S';
    int best = is_maximizing ? -100 : 100;

    for (const auto& move : moves)
    {
        SUSBoard next_board = sim_board;
        next_board.update_board(move);

        int score = minimax(next_board, next_symbol, !is_maximizing);

        best = is_maximizing
            ? std::max(best, score)
            : std::min(best, score);
    }

    return best;
}

std::optional<bgf::Move<char>> SUSSmartPlayer::choose_move()
{
    if (!boardPtr)
        return std::nullopt;

    auto cloned = boardPtr->clone();
    SUSBoard* sim_board = dynamic_cast<SUSBoard*>(cloned.get());
    if (!sim_board)
        return std::nullopt;

    int best_score = -100;
    std::optional<bgf::Move<char>> best_move;
    char opp_symbol = (symbol == 'S') ? 'U' : 'S';

    for (const auto& move : sim_board->get_valid_moves(symbol))
    {
        SUSBoard next_board = *sim_board;
        next_board.update_board(move);

        int score = minimax(next_board, opp_symbol, false);

        if (score > best_score)
        {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}

// Console UI
SUSConsoleUI::SUSConsoleUI()
    : bgf::ConsoleUI<char>(3)
{
}

std::array<std::shared_ptr<bgf::Player<char>>, 2>
SUSConsoleUI::setup_players()
{
    auto create_player = [this](const std::string& label, char symbol)
        -> std::shared_ptr<bgf::Player<char>>
    {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type)
        {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);

        case bgf::PlayerType::AI:
            return std::make_shared<SUSSmartPlayer>(name, symbol);

        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(
                name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player S", 'S'),
        create_player("Player U", 'U')
    };
}

std::optional<bgf::Move<char>>
SUSConsoleUI::get_human_move(const bgf::Player<char>& player)
{
    int x, y;

    std::cout << "\n" << player.get_name()
              << " (" << player.get_symbol()
              << "), enter x and y (0 to 2): ";

    while (!(std::cin >> x >> y) ||
           x < 0 || x > 2 || y < 0 || y > 2)
    {
        std::cin.clear();
        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n');

        std::cout << "Invalid input. Enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}