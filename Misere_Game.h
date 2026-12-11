#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>
class MisereBoard : public bgf::Board<char>
{
private:
    static constexpr char BLANK = ' ';

public:
    MisereBoard();
    bool update_board(const bgf::Move<char> &move) override;                  // write a move to the board
    bool undo_move(const bgf::Move<char> &move) override;                     // delete a move from the board
    bool is_win(const bgf::Player<char> &player) const override;              // check if the player has won
    bool is_lose(const bgf::Player<char> &player) const override;             // check if the player has lost
    bool is_draw(const bgf::Player<char> &player) const override;             // check if the game is draw
    std::unique_ptr<bgf::Board<char>> clone() const override;                 // create a copy
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override; // get all valid moves(empty cells)
};

// smart ai
class MisereMinimaxPlayer : public bgf::Player<char>
{
    int minimax(bgf::Board<char> &sim_board, int depth, bool is_maximizing) const;

public:
    MisereMinimaxPlayer(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};

class MisereConsoleUI : public bgf::ConsoleUI<char>
{
public:
    MisereConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char> &player) override;
};
