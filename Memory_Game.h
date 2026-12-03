#pragma once
#include "XO_Game.h"

class MemoryBoard : public XOBoard {
public:
    std::vector<std::vector<char>> get_display_matrix() const override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
};

