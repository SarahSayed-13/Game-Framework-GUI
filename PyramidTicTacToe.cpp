#include "PyramidTicTacToe.h"
#include <iostream>
#include <limits>
bool Pyramid_Tic_Tac_Toe_Board::update_board(const Move<char> &move)
{
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }
    board[x][y] = symbol;
    ++n_moves;
    return true;
}

bool Pyramid_Tic_Tac_Toe_Board::is_win(const Player<char> &player) const
{
    int arrRow[] = {-1, -1, 0, 1, 1, 1, 0, -1};
    int arrCol[] = {0, 1, 1, 1, 0, -1, -1, -1};
    char Symbol = player.get_symbol();
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 5; c++) {
            if (board[r][c] == Symbol) {
                for (int i = 0; i < 8; i++) {
                    int nRow = arrRow[i] + r;
                    int nCol = arrCol[i] + c;
                    int doubleRow = 2 * arrRow[i] + r;
                    int doubleCol = 2 * arrCol[i] + c;
                    if (nRow >= 0 && nRow < 3 && nCol >= 0 && nCol < 5 && doubleRow >= 0
                        && doubleRow < 3 && doubleCol >= 0 && doubleCol < 5
                        && board[nRow][nCol] == Symbol && board[doubleRow][doubleCol] == Symbol) {
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

bool Pyramid_Tic_Tac_Toe_Board::is_draw(const Player<char> &player) const
{
    return n_moves == 9 && !is_win(player);
}

vector<Move<char>> Pyramid_Tic_Tac_Toe_Board::get_valid_moves(char symbol) const
{
    vector<Move<char>> moves;
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.push_back({i, j, symbol});
            }
        }
    }
    return moves;
}

unique_ptr<Board<char>> Pyramid_Tic_Tac_Toe_Board::clone() const
{
    return make_unique<Pyramid_Tic_Tac_Toe_Board>(*this);
}

bool Pyramid_Tic_Tac_Toe_Board::undo_move(const Move<char> &move)
{
    int Row = move.get_x();
    int Column = move.get_y();

    if (!in_bounds(Row, Column) || board[Row][Column] == BLANK || board[Row][Column] == FORBIDDEN) {
        return false;
    }

    board[Row][Column] = BLANK;
    --n_moves;
    return true;
}

array<shared_ptr<Player<char>>, 2> Pyramid_Tic_Tac_Toe_ConsoleUI::setup_players()
{
    string Name = prompt_player_name("Player 1");
    PlayerType Type = prompt_player_type("Player 1");
    shared_ptr<Player<char>> P1;
    switch (Type) {
    case PlayerType::HUMAN:
        P1 = make_shared<Player<char>>(Name, 'X', Type);
        break;
    case PlayerType::RANDOM:
        P1 = make_shared<RandomPlayer<char>>(Name, 'X');
        break;
    case PlayerType::AI:
        P1 = make_shared<Pyramid_Tic_Tac_Toe_MinimaxPlayer>(Name, 'X');
        break;
    default:
        cout << "Wrong Type\n";
        break;
    }

    string Name2 = prompt_player_name("Player 2");
    PlayerType Type2 = prompt_player_type("Player 2");
    shared_ptr<Player<char>> P2;
    switch (Type2) {
    case PlayerType::HUMAN:
        P2 = make_shared<Player<char>>(Name2, 'O', Type2);
        break;
    case PlayerType::RANDOM:
        P2 = make_shared<RandomPlayer<char>>(Name2, 'O');
        break;
    case PlayerType::AI:
        P2 = make_shared<Pyramid_Tic_Tac_Toe_MinimaxPlayer>(Name2, 'O');
        break;
    default:
        cout << "Wrong Type\n";
        break;
    }
    return {P1, P2};
}

optional<Move<char>> Pyramid_Tic_Tac_Toe_ConsoleUI::get_human_move(const Player<char> &player)
{
    int Row;
    int Column;
    cout << "It is your turn " << player.get_name() << ":-) \n";
    cout << "Your Symbol is " << player.get_symbol() << ";-) \n";

    do {
        cout << "Enter the Position of The Row\n";
        cin >> Row;
    } while (Row < 0 || Row >= 3);
    do {
        cout << "Enter the Position of The Column\n";
        cin >> Column;
    } while (Column < 0 || Column >= 5);

    return Move(Row, Column, player.get_symbol());
}

char Pyramid_Tic_Tac_Toe_MinimaxPlayer::opponent_symbol() const
{
    return get_symbol() == 'X' ? 'O' : 'X';
}

int Pyramid_Tic_Tac_Toe_MinimaxPlayer::minimax(Board<char> &sim_board,
                                               int depth,
                                               bool is_maximizing) const
{
    Player<char> self_probe(this->name, this->symbol, PlayerType::AI);
    Player<char> opp_probe("Opponent", opponent_symbol(), PlayerType::HUMAN);

    if (sim_board.is_win(self_probe))
        return 10 - depth;
    if (sim_board.is_win(opp_probe))
        return depth - 10;
    if (sim_board.is_draw(self_probe))
        return 0;

    if (is_maximizing) {
        int best_score = numeric_limits<int>::min();
        for (const auto &move : sim_board.get_valid_moves(this->symbol)) {
            sim_board.update_board(move);
            best_score = max(best_score, minimax(sim_board, depth + 1, false));
            sim_board.undo_move(move);
        }
        return best_score;
    } else {
        int best_score = numeric_limits<int>::max();
        for (const auto &move : sim_board.get_valid_moves(opponent_symbol())) {
            sim_board.update_board(move);
            best_score = min(best_score, minimax(sim_board, depth + 1, true));
            sim_board.undo_move(move);
        }
        return best_score;
    }
}

Pyramid_Tic_Tac_Toe_MinimaxPlayer::Pyramid_Tic_Tac_Toe_MinimaxPlayer(string name, char symbol)
    : Player<char>(move(name), symbol, PlayerType::AI) {};
optional<Move<char>> Pyramid_Tic_Tac_Toe_MinimaxPlayer::choose_move()
{
    const Board<char> *board = this->get_board_ptr();
    if (!board)
        return nullopt;

    unique_ptr<Board<char>> sim_board = board->clone();
    if (!sim_board)
        return nullopt;

    vector<Move<char>> candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty())
        return std::nullopt;

    int best_score = numeric_limits<int>::min();
    optional<Move<char>> best_move = nullopt;

    for (const auto &move : candidates) {
        sim_board->update_board(move);
        int score = minimax(*sim_board, 0, false);
        sim_board->undo_move(move);
        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }
    return best_move;
}
