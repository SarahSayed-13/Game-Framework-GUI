#pragma once
#include "BoardGame_Framework.h"
using namespace bgf;
using namespace std;
class Tic_Tac_ToeBoard : public Board<char>
{
private:
    static constexpr char BLANK = ' ';

public:
    Tic_Tac_ToeBoard()
        : Board(4, 4, BLANK)
    {
        board[0][0] = 'O', board[0][1] = 'X', board[0][2] = 'O', board[0][3] = 'X',
        board[3][0] = 'X', board[3][1] = 'O', board[3][2] = 'X', board[3][3] = 'O';
    };
    bool update_board(const Move<char> &move) override;
    bool is_win(const Player<char> &player) const override;
    bool is_draw(const Player<char> &player) const override;
    vector<Move<char>> get_valid_moves(char symbol) const override;
    unique_ptr<Board<char>> clone() const override;
    bool undo_move(const Move<char> &move) override;
};
class Tic_Tac_ToeConsoleUI : public ConsoleUI<char>
{
public:
    array<shared_ptr<Player<char>>, 2> setup_players() override;
    optional<Move<char>> get_human_move(const Player<char> &player) override;
};
class Tic_Tac_ToeMinimaxPlayer : public Player<char>
{
private:
    char opponent_symbol() const;
    int minimax(Board<char> &sim_board, int depth, bool is_maximizing) const;

public:
    Tic_Tac_ToeMinimaxPlayer(string name, char symbol);
    optional<Move<char>> choose_move() override;
};
