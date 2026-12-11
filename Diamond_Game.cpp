#include "Diamond_Game.h"
#include <iostream>
#include <limits>
#include <algorithm>
#include <cstdlib>

DiamondBoard::DiamondBoard() : bgf::Board<char>(7, 7, '.')
{
    for (int i = 0; i < 7; ++i)
    {
        for (int j = 0; j < 7; ++j)
        {
            if (is_valid_cell(i, j))
            {
                board[i][j] = BLANK;
            }
        }
    }
}

// Check if cell is valid
bool DiamondBoard::is_valid_cell(int x, int y) const
{
    if (x < 0 || x >= 7 || y < 0 || y >= 7)
        return false;

    return abs(x - 3) + abs(y - 3) <= 3;
}

// Update board with a move
bool DiamondBoard::update_board(const bgf::Move<char>& move)
{
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!is_valid_cell(x, y) || board[x][y] != BLANK)
    {
        return false;
    }

    board[x][y] = sym;
    n_moves++;

    return true;
}

bool DiamondBoard::undo_move(const bgf::Move<char>& move)
{
    int x = move.get_x();
    int y = move.get_y();

    if (!is_valid_cell(x, y) || board[x][y] == BLANK)
    {
        return false;
    }

    board[x][y] = BLANK;
    n_moves--;

    return true;
}

bool DiamondBoard::is_win(const bgf::Player<char>& player) const
{
    char s = player.get_symbol();
//{horizontal,vertical,diagonal toward right,diagonal toward left}  
    const int dx[] = {0, 1, 1, 1};
    const int dy[] = {1, 0, 1, -1};

    std::vector<std::vector<std::pair<int, int>>> lines3;//{row,column}-->consist 3 cells respectively    
    std::vector<std::vector<std::pair<int, int>>> lines4;//{row,column}    

    for (int x = 0; x < 7; ++x)
    {
        for (int y = 0; y < 7; ++y)
        {
            for (int d = 0; d < 4; ++d)//directions
            {
                for (int len = 3; len <= 4; ++len)
                {
                    std::vector<std::pair<int, int>> line;
                    bool valid = true;

                    for (int k = 0; k < len; ++k)
                    {
                        int nx = x + dx[d] * k;
                        int ny = y + dy[d] * k;

                        if (!is_valid_cell(nx, ny) || board[nx][ny] != s)
                        {
                            valid = false;
                            break;
                        }

                        line.push_back({nx, ny});
                    }

                    if (valid)
                    {
                        if (len == 3)
                            lines3.push_back(line);
                        else
                            lines4.push_back(line);
                    }
                }
            }
        }
    }

    for (const auto& line3 : lines3)
    {
        for (const auto& line4 : lines4)
        {
            int direction3_x = line3[1].first - line3[0].first;
            int direction3_y = line3[1].second - line3[0].second;

            int direction4_x = line4[1].first - line4[0].first;
            int direction4_y = line4[1].second - line4[0].second;

            //  two lines must have different directions
            if (direction3_x == direction4_x &&
                direction3_y == direction4_y)
            {
                continue;//go to next comparison
            }

            int common_cells = 0;

            for (const auto& cell3 : line3)
            {
                for (const auto& cell4 : line4)
                {
                    if (cell3 == cell4)
                    {
                        common_cells++;
                    }
                }
            }

            if (common_cells <= 1)
            {
                return true;
            }
        }
    }

    return false;
}



bool DiamondBoard::is_lose(const bgf::Player<char>& player) const
{
    return false;//no condition for losing 
}





bool DiamondBoard::is_draw(const bgf::Player<char>& player) const
{
    return n_moves == 25 && !is_win(player);
}



std::unique_ptr<bgf::Board<char>> DiamondBoard::clone() const
{
    return std::make_unique<DiamondBoard>(*this);
}


std::vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;
    moves.reserve(25 - n_moves);//total moves=25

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
DiamondMinimaxPlayer::DiamondMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI)
{
}

int DiamondMinimaxPlayer::minimax(
    bgf::Board<char>& sim_board,
    int depth,
    bool is_maximizing) const
{
    char opp_symbol = (symbol == 'X') ? 'O' : 'X';

    bgf::Player<char> me(name, symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp("Opponent", opp_symbol, bgf::PlayerType::HUMAN);

    if (sim_board.is_win(me))
        return 10 - depth;

    if (sim_board.is_win(opp))
        return depth - 10;//if opponent wins, return negative score

    if (sim_board.is_draw(me))
        return 0;

    if (depth >= 2)
        return 0;//as 25 moves are possible, we limit depth to 2 for performance

    int best = is_maximizing ? -100 : 100;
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

std::optional<bgf::Move<char>> DiamondMinimaxPlayer::choose_move()
{
    if (!boardPtr)
        return std::nullopt;

    auto sim_board = boardPtr->clone();

    int best_score = -100;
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

DiamondConsoleUI::DiamondConsoleUI()
    : bgf::ConsoleUI<char>(7)
{
}


std::array<std::shared_ptr<bgf::Player<char>>, 2>
DiamondConsoleUI::setup_players()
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
            return std::make_shared<DiamondMinimaxPlayer>(name, symbol);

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
DiamondConsoleUI::get_human_move(const bgf::Player<char>& player)
{
    int x, y;

    std::cout << "\n" << player.get_name()
              << " (" << player.get_symbol()
              << "), enter x and y (0 to 6): ";

    while (!(std::cin >> x >> y) ||
           x < 0 || x > 6 || y < 0 || y > 6)
    {
        std::cin.clear();
        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n');

        std::cout << "Invalid input. Enter two numbers between 0 and 6: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}