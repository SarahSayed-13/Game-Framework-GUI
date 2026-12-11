#include "TicTacToe.h"
#include <iostream>
#include <limits>
bool Tic_Tac_ToeBoard::update_board(const Move<char> &move)
{
    if (!move.has_origin()) {
        return false;
    }

    int oldRow = move.get_from_x().value();
    int oldColumn = move.get_from_y().value();
    int Row = move.get_x();
    int Column = move.get_y();
    bool flag = false;
    if (!in_bounds(Row, Column)) {
        return false;
    }
    if (!in_bounds(oldRow, oldColumn)) {
        return false;
    }
    if (board[oldRow][oldColumn] != move.get_symbol()) {
        return false;
    }
    if (board[Row][Column] != BLANK) {
        return false;
    }
    int arrRow[] = {-1, 0, 1, 0};
    int arrCol[] = {0, 1, 0, -1};
    for (int i = 0; i < 4; i++) {
        int nRow = oldRow + arrRow[i];
        int nCol = oldColumn + arrCol[i];
        if (Row == nRow && Column == nCol) {
            flag = true;
            break;
        }
    }
    if (flag == false) {
        return false;
    }

    board[oldRow][oldColumn] = BLANK;
    board[Row][Column] = move.get_symbol();

    n_moves++;
    return true;
}

bool Tic_Tac_ToeBoard::is_win(const Player<char> &player) const
{
    char Symbol = player.get_symbol();
    for (int r = 0; r < 4; r++) {
        if ((board[r][0] == Symbol && board[r][1] == Symbol && board[r][2] == Symbol)
            || (board[r][1] == Symbol && board[r][2] == Symbol && board[r][3] == Symbol)) {
            return true;
        }
    }
    for (int c = 0; c < 4; c++) {
        if ((board[0][c] == Symbol && board[1][c] == Symbol && board[2][c] == Symbol)
            || (board[1][c] == Symbol && board[2][c] == Symbol && board[3][c] == Symbol)) {
            return true;
        }
    }
    if ((board[0][0] == Symbol && board[1][1] == Symbol && board[2][2] == Symbol)
        || (board[1][1] == Symbol && board[2][2] == Symbol && board[3][3] == Symbol)) {
        return true;
    }
    if ((board[0][3] == Symbol && board[1][2] == Symbol && board[2][1] == Symbol)
        || (board[1][2] == Symbol && board[2][1] == Symbol && board[3][0] == Symbol)) {
        return true;
    }
    if (board[0][2] == Symbol && board[1][1] == Symbol && board[2][0] == Symbol) {
        return true;
    }
    if (board[1][3] == Symbol && board[3][1] == Symbol && board[2][2] == Symbol) {
        return true;
    }
    if (board[0][1] == Symbol && board[1][2] == Symbol && board[2][3] == Symbol) {
        return true;
    }
    if (board[1][0] == Symbol && board[2][1] == Symbol && board[3][2] == Symbol) {
        return true;
    }
    return false;
}

bool Tic_Tac_ToeBoard::is_draw(const Player<char> &player) const
{
    return (!is_win(player)) && (n_moves >= 50);
}

vector<Move<char>> Tic_Tac_ToeBoard::get_valid_moves(char symbol) const
{
    vector<Move<char>> moves;

    int arrRow[] = {-1, 0, 1, 0};
    int arrCol[] = {0, 1, 0, -1};
    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 4; c++) {
            if (board[r][c] == symbol) {
                for (int i = 0; i < 4; i++) {
                    int nRow = arrRow[i] + r;
                    int nCol = arrCol[i] + c;
                    if (nRow >= 0 && nRow < 4 && nCol >= 0 && nCol < 4
                        && board[nRow][nCol] == BLANK) {
                        moves.push_back({nRow, nCol, symbol, r, c});
                    }
                }
            }
        }
    }
    return moves;
}

unique_ptr<Board<char>> Tic_Tac_ToeBoard::clone() const
{
    return make_unique<Tic_Tac_ToeBoard>(*this);
}

bool Tic_Tac_ToeBoard::undo_move(const Move<char> &move)
{
    if (!move.has_origin()) {
        return false;
    }
    int oldRow = move.get_from_x().value();
    int oldColumn = move.get_from_y().value();
    int Row = move.get_x();
    int Column = move.get_y();
    if (!in_bounds(Row, Column)) {
        return false;
    }
    if (!in_bounds(oldRow, oldColumn)) {
        return false;
    }
    if (board[Row][Column] != move.get_symbol()) {
        return false;
    }
    if (board[oldRow][oldColumn] != BLANK) {
        return false;
    }
    board[Row][Column] = BLANK;
    board[oldRow][oldColumn] = move.get_symbol();
    --n_moves;
    return true;
}

array<shared_ptr<Player<char>>, 2> Tic_Tac_ToeConsoleUI::setup_players()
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
        P1 = make_shared<Tic_Tac_ToeMinimaxPlayer>(Name, 'X');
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
        P2 = make_shared<Tic_Tac_ToeMinimaxPlayer>(Name2, 'O');
        break;
    default:
        cout << "Wrong Type\n";
        break;
    }
    return {P1, P2};
}

optional<Move<char>> Tic_Tac_ToeConsoleUI::get_human_move(const Player<char> &player)
{
    int Row;
    int Column;
    int oldRow;
    int oldColumn;
    cout << "It is your turn " << player.get_name() << ":-) \n";
    cout << "Your Symbol is " << player.get_symbol() << ";-) \n";
    do {
        cout << "Enter the Position of The old Row\n";
        cin >> oldRow;
    } while (oldRow < 0 || oldRow >= 4);
    do {
        cout << "Enter the Position of The old Column\n";
        cin >> oldColumn;
    } while (oldColumn < 0 || oldColumn >= 4);
    do {
        cout << "Enter the Position of The New Row\n";
        cin >> Row;
    } while (Row < 0 || Row >= 4);
    do {
        cout << "Enter the Position of The New Column\n";
        cin >> Column;
    } while (Column < 0 || Column >= 4);

    return Move(Row, Column, player.get_symbol(), oldRow, oldColumn);
}

char Tic_Tac_ToeMinimaxPlayer::opponent_symbol() const
{
    return get_symbol() == 'X' ? 'O' : 'X';
}

int Tic_Tac_ToeMinimaxPlayer::minimax(Board<char> &sim_board, int depth, bool is_maximizing) const
{
    Player<char> self_probe(this->name, this->symbol, PlayerType::AI);
    Player<char> opp_probe("Opponent", opponent_symbol(), PlayerType::HUMAN);

    if (sim_board.is_win(self_probe))
        return 10 - depth;
    if (sim_board.is_win(opp_probe))
        return depth - 10;
    if (sim_board.is_draw(self_probe))
        return 0;
    if (depth >= 5) {
        return 0;
    }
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

Tic_Tac_ToeMinimaxPlayer::Tic_Tac_ToeMinimaxPlayer(string name, char symbol)
    : Player<char>(move(name), symbol, PlayerType::AI)
{}
optional<bgf::Move<char>> Tic_Tac_ToeMinimaxPlayer::choose_move()
{
    const Board<char> *board = this->get_board_ptr();
    if (!board)
        return nullopt;

    unique_ptr<Board<char>> sim_board = board->clone();
    if (!sim_board)
        return nullopt;

    vector<Move<char>> candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty())
        return nullopt;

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
