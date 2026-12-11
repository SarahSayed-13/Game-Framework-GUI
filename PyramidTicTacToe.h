#pragma once
#include "BoardGame_Framework.h"
using namespace bgf;
using namespace std;
class Pyramid_Tic_Tac_Toe_Board : public Board<char>
{
private:
    static constexpr char BLANK = ' ';
    static constexpr char FORBIDDEN = '#';

public:
    Pyramid_Tic_Tac_Toe_Board()
        : Board(3, 5, BLANK)
    {
        board[0][0] = '#', board[0][1] = '#', board[1][0] = '#', board[0][3] = '#',
        board[0][4] = '#', board[1][4] = '#';
    }
    bool update_board(const Move<char> &move) override;
    bool is_win(const Player<char> &player) const override;
    bool is_draw(const Player<char> &player) const override;
    vector<Move<char>> get_valid_moves(char symbol) const override;
    unique_ptr<Board<char>> clone() const override;
    bool undo_move(const Move<char> &move) override;
};
class Pyramid_Tic_Tac_Toe_ConsoleUI : public ConsoleUI<char>
{
public:
    array<shared_ptr<Player<char>>, 2> setup_players() override;
    optional<Move<char>> get_human_move(const Player<char> &player) override;
};
class Pyramid_Tic_Tac_Toe_MinimaxPlayer : public Player<char>
{
private:
    char opponent_symbol() const;
    int minimax(Board<char> &sim_board, int depth, bool is_maximizing) const;

public:
    Pyramid_Tic_Tac_Toe_MinimaxPlayer(string name, char symbol);
    optional<Move<char>> choose_move() override;
};
