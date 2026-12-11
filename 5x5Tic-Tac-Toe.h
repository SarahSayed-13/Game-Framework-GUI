#pragma once

#include "BoardGame_Framework.h"
using namespace std;
using namespace bgf;


class Tic_Tac_Toe : public Board<char>
{
private:
    static constexpr char BLANK = ' ';

public:

    Tic_Tac_Toe();

    bool update_board(const Move<char> & move);

    bool undo_move(const Move<char> & move);

    bool is_win(const Player<char> &player) const;
    bool is_lose(const Player<char> &player) const;
    bool is_draw(const Player<char> &player) const;

    int CountSequences(const Board<char>&board, char symbol) const;

    unique_ptr<Board<char>> clone() const;
    vector<Move<char>> get_valid_moves(char symbol) const;
};

class Tic_Tac_Toe_AI : public Player<char>
{
private:
    char opponent_symbol() const;
    int minimax(Board<char> & sim_board, int depth, bool is_maximizing) const;

public:

    Tic_Tac_Toe_AI(string name, char symbol);

    optional<Move<char>> choose_move();

};


class Tic_Tac_Toe_ConsoleUI : public ConsoleUI<char>
{
public:
    Tic_Tac_Toe_ConsoleUI();

    array<shared_ptr<Player<char>>, 2> setup_players();
    optional<Move<char>> get_human_move(const Player<char> &player);
};

