#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

// Board logic
class SUSBoard : public bgf::Board<char>
{
private:
    static constexpr char BLANK = ' ';
    int scoreS = 0;
    int scoreU = 0;

    int count_total_sus() const;

public:
    SUSBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    int get_score_s() const { return scoreS; }
    int get_score_u() const { return scoreU; }
};

// Smart AI
class SUSSmartPlayer : public bgf::Player<char>
{
private:
    int minimax(SUSBoard& sim_board, char current_symbol, bool is_maximizing) const;

public:
    SUSSmartPlayer(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};

// Console UI
class SUSConsoleUI : public bgf::ConsoleUI<char>
{
public:
    SUSConsoleUI();
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};