
#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

    class SUSBoard : public bgf::Board<char> {
    private:
        static constexpr char BLANK = ' ';
        std::array<int, 2> scores{ 0, 0 };

        int count_sus(int x, int y, char letter) const;

    public:
        SUSBoard();

        bool update_board(const bgf::Move<char>& move) override;
        bool is_win(const bgf::Player<char>& player) const override;
        bool is_lose(const bgf::Player<char>& player) const override;
        bool is_draw(const bgf::Player<char>& player) const override;
        std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

        int get_score(int player_index) const { return scores[player_index]; }
        static int player_index(char id) {
            if (id == '1') {
                return 0;
            }
            else {
                return 1;
            }
        }
    };

    class SUSConsoleUI : public bgf::ConsoleUI<char> {
    private:
        std::shared_ptr<SUSBoard> board;

    public:
         SUSConsoleUI(std::shared_ptr<SUSBoard> b);

        std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
        std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
    };


