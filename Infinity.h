#pragma once
#include "BoardGame_Framework.h"
#include <iostream>
#include <string>
#include <optional>
#include <memory>
#include <array>


class Infinity._UI :public bgf::ConsoleUI<char>{

    public: 
    Infinity_UI();
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;

};

