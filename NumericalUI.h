#pragma once

#include "BoardGame_Framework.h"
#include <iostream>
#include <optional>

class NumericalUI : public bgf::ConsoleUI<int>
{
public:
    NumericalUI() : bgf::ConsoleUI<int>(3) {}

    std::array<std::shared_ptr<bgf::Player<int>>, 2>
        setup_players() override;

    std::optional<bgf::Move<int>>
        get_human_move(const bgf::Player<int>& player) override;
};