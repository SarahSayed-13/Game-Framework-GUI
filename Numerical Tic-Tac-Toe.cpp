#include "Numerical Tic-Tac-Toe.h"
#include "Numerical_AI.h"
#include <iostream>

bool NumericalBoard::update_board(const Move<int> &move)
{
    int Row = move.get_x();
    int Column = move.get_y();
    int Symbol = move.get_symbol();
    if (!in_bounds(Row, Column)) {
        return false;
    }
    if (get_cell(Row, Column) != BLANK) {
        return false;
    }
    if (Symbol < 1 || Symbol > 9) {
        return false;
    }
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (get_cell(i, j) == Symbol) {
                return false;
            }
        }
    }
    board[Row][Column] = Symbol;
    n_moves++;
    return true;
}

bool NumericalBoard::is_win(const Player<int> &player) const
{
    for (int i = 0; i < 3; i++) {
        int sum = 0;
        if (board[i][0] != BLANK && board[i][1] != BLANK && board[i][2] != BLANK) {
            sum += board[i][0] + board[i][1] + board[i][2];
            if (sum == 15) {
                return true;
            }
        }
    }
    for (int j = 0; j < 3; j++) {
        int Sum = 0;
        if (board[0][j] != BLANK && board[1][j] != BLANK && board[2][j] != BLANK) {
            Sum += board[0][j] + board[1][j] + board[2][j];
            if (Sum == 15) {
                return true;
            }
        }
    }
    if (board[0][0] != BLANK && board[1][1] != BLANK && board[2][2] != BLANK) {
        int Sum = 0;
        Sum += board[0][0] + board[1][1] + board[2][2];
        if (Sum == 15) {
            return true;
        }
    }
    if (board[0][2] != BLANK && board[1][1] != BLANK && board[2][0] != BLANK) {
        int Sum = 0;
        Sum += board[0][2] + board[1][1] + board[2][0];
        if (Sum == 15) {
            return true;
        }
    }
    return false;
}

bool NumericalBoard::is_draw(const Player<int> &player) const
{
    return (n_moves == 9 && !(is_win(player)));
}

vector<Move<int>> NumericalBoard::get_valid_moves(int symbol) const
{
    vector<Move<int>> moves;
    int Start = symbol;
    for (int i = Start; i <= 9; i += 2) {
        bool used = false;
        for (int row = 0; row < 3; row++) {
            for (int col = 0; col < 3; col++) {
                if (get_cell(row, col) == i) {
                    used = true;
                }
            }
        }
        if (used == false) {
            for (int row = 0; row < 3; row++) {
                for (int col = 0; col < 3; col++) {
                    if (get_cell(row, col) == BLANK) {
                        moves.push_back({row, col, i});
                    }
                }
            }
        }
    }

    return moves;
}

unique_ptr<Board<int>> NumericalBoard::clone() const
{
    return make_unique<NumericalBoard>(*this);
}

bool NumericalBoard::undo_move(const Move<int> &move)
{
    int Row = move.get_x();
    int Column = move.get_y();

    if (!in_bounds(Row, Column) || board[Row][Column] == BLANK) {
        return false;
    }

    board[Row][Column] = BLANK;
    --n_moves;
    return true;
}

array<shared_ptr<Player<int>>, 2> NumericalConsoleUI::setup_players()
{
    string Name = prompt_player_name("Player 1");
    PlayerType Type = prompt_player_type("Player 1");
    shared_ptr<Player<int>> P1;
    switch (Type) {
    case PlayerType::HUMAN:
        P1 = make_shared<Player<int>>(Name, 1, Type);
        break;
    case PlayerType::RANDOM:
        P1 = make_shared<RandomPlayer<int>>(Name, 1);
        break;
    case PlayerType::AI:
        P1 = make_shared<NumericalAIPlayer>(Name, 1);
        break;
    default:
        cout << "Wrong Type\n";
        break;
    }

    string Name2 = prompt_player_name("Player 2");
    PlayerType Type2 = prompt_player_type("Player 2");
    shared_ptr<Player<int>> P2;
    switch (Type2) {
    case PlayerType::HUMAN:
        P2 = make_shared<Player<int>>(Name2, 2, Type2);
        break;
    case PlayerType::RANDOM:
        P2 = make_shared<RandomPlayer<int>>(Name2, 2);
        break;
    case PlayerType::AI:
        P2 = make_shared<NumericalAIPlayer>(Name2, 2);
        break;
    default:
        cout << "Wrong Type\n";
        break;
    }
    return {P1, P2};
}

optional<Move<int>> NumericalConsoleUI::get_human_move(const Player<int> &player)
{
    int Row;
    int Column;
    int Symbol;
    cout << " It is Your Turn " << player.get_name() << endl;
    if (player.get_symbol() == 1) {
        cout << "Odd Numbers  1 3 5 7 9\n";
    } else if (player.get_symbol() == 2) {
        cout << "Even Numbers 2 4 6 8 \n";
    }
    do {
        cout << "Please,Enter the Position  of The Row\n";
        cin >> Row;
    } while (Row < 0 || Row >= 3);

    do {
        cout << "Please,Enter the Position  of The Column\n";
        cin >> Column;
    } while (Column < 0 || Column >= 3);
    do {
        cout << "Pleae,Enter the Number\n";

        cin >> Symbol;

    } while (Symbol < 1 || Symbol > 9 || Symbol % 2 != player.get_symbol() % 2);

    return Move(Row, Column, Symbol);
}
