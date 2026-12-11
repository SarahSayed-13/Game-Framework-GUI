#include "FourInRow.h"
#include <algorithm>
#include <iostream>
#include <limits>

FourInARowBoard::FourInARowBoard() : bgf::Board<char>(6, 7, BLANK)
{
}

// Drop symbol into the lowest available row in the chosen column
bool FourInARowBoard::update_board(const bgf::Move<char>& move)
{
    int col = move.get_y();
    char sym = move.get_symbol();

    if (col < 0 || col >= 7)
        return false;

    for (int r = 5; r >= 0; --r)
    {
        if (board[r][col] == BLANK)
        {
            board[r][col] = sym;
            n_moves++;
            return true;
        }
    }

    return false; // column is full
}

// Remove top piece from the column (used by Minimax)
bool FourInARowBoard::undo_move(const bgf::Move<char>& move)
{
    int col = move.get_y();

    if (col < 0 || col >= 7)
        return false;

    for (int r = 0; r < 6; ++r)
    {
        if (board[r][col] != BLANK)
        {
            board[r][col] = BLANK;
            n_moves--;
            return true;
        }
    }

    return false;
}

// Check 4 consecutive symbols (horizontal, vertical, and both diagonals)
bool FourInARowBoard::is_win(const bgf::Player<char>& player) const
{
    char s = player.get_symbol();

    // Horizontal
    for (int r = 0; r < 6; ++r)
    {
        for (int c = 0; c <= 3; ++c)
        {
            if (board[r][c] == s && board[r][c + 1] == s &&
                board[r][c + 2] == s && board[r][c + 3] == s)
                return true;
        }
    }

    // Vertical
    for (int r = 0; r <= 2; ++r)
    {
        for (int c = 0; c < 7; ++c)
        {
            if (board[r][c] == s && board[r + 1][c] == s &&
                board[r + 2][c] == s && board[r + 3][c] == s)
                return true;
        }
    }

    // Diagonal down-right
    for (int r = 0; r <= 2; ++r)
    {
        for (int c = 0; c <= 3; ++c)
        {
            if (board[r][c] == s && board[r + 1][c + 1] == s &&
                board[r + 2][c + 2] == s && board[r + 3][c + 3] == s)
                return true;
        }
    }

    // Diagonal up-right
    for (int r = 3; r < 6; ++r)
    {
        for (int c = 0; c <= 3; ++c)
        {
            if (board[r][c] == s && board[r - 1][c + 1] == s &&
                board[r - 2][c + 2] == s && board[r - 3][c + 3] == s)
                return true;
        }
    }

    return false;
}

bool FourInARowBoard::is_lose(const bgf::Player<char>& player) const
{
    return false;
}

bool FourInARowBoard::is_draw(const bgf::Player<char>& player) const
{
    return n_moves == 42 && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> FourInARowBoard::clone() const
{
    return std::make_unique<FourInARowBoard>(*this);
}

// One move per non-full column
std::vector<bgf::Move<char>> FourInARowBoard::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;

    for (int c = 0; c < 7; ++c)
    {
        if (board[0][c] == BLANK)
        {
            moves.emplace_back(0, c, symbol);
        }
    }

    return moves;
}

// Smart AI
FourInARowSmartPlayer::FourInARowSmartPlayer(std::string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI)
{
}

int FourInARowSmartPlayer::minimax(
    bgf::Board<char>& sim_board,
    int depth,
    bool is_maximizing) const
{
    char opp_symbol = (symbol == 'X') ? 'O' : 'X';

    bgf::Player<char> me(name, symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp("Opponent", opp_symbol, bgf::PlayerType::HUMAN);

    if (sim_board.is_win(me))
        return 100 - depth;

    if (sim_board.is_win(opp))
        return depth - 100;

    if (sim_board.is_draw(me) || depth >= 4)
        return 0; // limit depth to 4 for fast execution on 6x7 board

    int best = is_maximizing ? -1000 : 1000;
    char turn = is_maximizing ? symbol : opp_symbol;

    for (const auto& move : sim_board.get_valid_moves(turn))
    {
        sim_board.update_board(move);
        int score = minimax(sim_board, depth + 1, !is_maximizing);
        sim_board.undo_move(move);

        best = is_maximizing
            ? std::max(best, score)
            : std::min(best, score);
    }

    return best;
}

std::optional<bgf::Move<char>> FourInARowSmartPlayer::choose_move()
{
    if (!boardPtr)
        return std::nullopt;

    auto sim_board = boardPtr->clone();

    int best_score = -1000;
    std::optional<bgf::Move<char>> best_move;

    for (const auto& move : sim_board->get_valid_moves(symbol))
    {
        sim_board->update_board(move);
        int score = minimax(*sim_board, 0, false);
        sim_board->undo_move(move);

        if (score > best_score)
        {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}

// Console UI
FourInARowConsoleUI::FourInARowConsoleUI()
    : bgf::ConsoleUI<char>(7)
{
}

std::array<std::shared_ptr<bgf::Player<char>>, 2>
FourInARowConsoleUI::setup_players()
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
            return std::make_shared<FourInARowSmartPlayer>(name, symbol);

        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(
                name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>>
FourInARowConsoleUI::get_human_move(const bgf::Player<char>& player)
{
    int col;

    std::cout << "\n" << player.get_name()
              << " (" << player.get_symbol()
              << "), enter column (0 to 6): ";

    while (!(std::cin >> col) || col < 0 || col > 6)
    {
        std::cin.clear();
        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n');

        std::cout << "Invalid input. Enter a column number between 0 and 6: ";
    }

    return bgf::Move<char>(0, col, player.get_symbol());
}