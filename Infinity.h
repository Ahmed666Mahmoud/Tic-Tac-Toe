#pragma once
#include "BoardGame_Framework.h"
#include <deque>
#include <utility>
#include <vector>
#include <iostream>
#include <string>
#include <optional>
#include <memory>
#include <array>


class InfinityTicTacToeBoard : public bgf::Board<char>
{
private:
    static constexpr char BLANK = ' ';

    std::deque<std::pair<int, int>> move_order;

    char winning_symbol = BLANK;

    bool has_three_in_a_row(char symbol) const;

public:
    InfinityTicTacToeBoard();

    bool update_board(const bgf::Move<char>& move) override;

    bool is_win(const bgf::Player<char>& player) const override;

    bool is_lose(const bgf::Player<char>& player) const override;

    bool is_draw(const bgf::Player<char>& player) const override;

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class Infinity_UI :public bgf::ConsoleUI<char> {

public:
    Infinity_UI();
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;

};
