#pragma once
#include "BoardGame_Framework.h"
#include <vector>
using namespace bgf;
using namespace std;
class NumericalBoard : public Board<int>
{
private:
    static constexpr int BLANK = 0;

public:
    NumericalBoard()
        : Board<int>(3, 3, BLANK) {};
    bool update_board(const Move<int> &move) override;
    bool is_win(const Player<int> &player) const override;
    bool is_draw(const Player<int> &player) const override;
    vector<Move<int>> get_valid_moves(int symbol) const override;
    unique_ptr<Board<int>> clone() const override;
    bool undo_move(const Move<int> &move) override;
};
class NumericalConsoleUI : public ConsoleUI<int>
{
public:
    array<shared_ptr<Player<int>>, 2> setup_players() override;
    optional<Move<int>> get_human_move(const Player<int> &player) override;
};