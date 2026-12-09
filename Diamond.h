#pragma once

#include "BoardGame_Framework.h"

class DiamondBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    static constexpr char BLOCKED = '#';
    static constexpr int SIZE = 7;
    static constexpr int CENTER = 3;

    struct LineMatch {
        int dir_idx;
        std::vector<std::pair<int, int>> cells;
    };

    bool is_playable(int r, int c) const;

public:
    DiamondBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::vector<LineMatch> find_lines_of_length(char sym, int length) const;
    bool has_winning_pair(char sym) const;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class DiamondMinimaxPlayer : public bgf::Player<char> {
private:
    static constexpr int MAX_DEPTH = 5;

    char opponent_symbol() const;
    int evaluate_board(const DiamondBoard& sim_board) const;
    int minimax(DiamondBoard& sim_board, int depth, int alpha, int beta, bool is_maximizing) const;

public:
    DiamondMinimaxPlayer(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};

class DiamondConsoleUI : public bgf::ConsoleUI<char> {
public:
    DiamondConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
