#pragma once

#include "BoardGame_Framework.h"

class NumericalBoard : public bgf::Board<int>
{
private:
    static constexpr char BLANK = 0;
    std::array<bool, 10> used = {};

public:
    NumericalBoard();

    bool update_board(const bgf::Move<int> &move) override;
    bool is_win(const bgf::Player<int> &player) const override;
    bool is_draw(const bgf::Player<int> &player) const override;

    std::vector<bgf::Move<int>> get_valid_moves(int symbol) const override;

};

class NumericalConsoleUI : public bgf::ConsoleUI<int>
{

};
