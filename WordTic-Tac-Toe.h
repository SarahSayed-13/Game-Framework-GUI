#pragma once

#include "BoardGame_Framework.h"
#include <unordered_set>

using namespace std;
using namespace bgf;

class Word_Tic_Tac_Toe : public Board<char>
{
private:
    static constexpr char BLANK =' ';

public:

    Word_Tic_Tac_Toe();
    bool update_board(const Move<char> &move);
    bool is_update(const Move<char> &move);
    bool undo_move(const Move<char> &move);
    bool is_win(const Player<char> &player) const;
    bool is_lose(const Player<char> &player) const;
    bool is_draw(const Player<char> &player) const;

    vector<string> get_dic(const string& filename) const;
    bool found_in_dic(vector<string> &all_words_in_dic,vector<string> & all_words_in_board) const;
    vector<string> get_all_words_in_board(const Board<char> &board) const;

    unique_ptr<Board<char>> clone() const;
    vector<Move<char>> get_valid_moves(char symbol) const;
};

#include <unordered_set>

class Word_Tic_Tac_Toe_AI : public Player<char>
{
private:
    unordered_set<string> dictionary;

    bool has_word(const Board<char>& b) const;
    void load_dictionary(const string& filename);

public:
    Word_Tic_Tac_Toe_AI(string name);
    optional<Move<char>> choose_move() override;
};

class Word_Tic_Tac_Toe_ConsoleUI : public ConsoleUI<char>
{
public:
    Word_Tic_Tac_Toe_ConsoleUI();

    array<shared_ptr<Player<char>>, 2> setup_players();
    optional<Move<char>> get_human_move(const Player<char> &player);
};

