#include <iostream>
#include <limits>
#include "Infinity.h"



InfinityTicTacToeBoard::InfinityTicTacToeBoard()
    : bgf::Board<char>(3, 3, BLANK)
{
}

bool InfinityTicTacToeBoard::has_three_in_a_row(char symbol) const
{
    for (int row = 0; row < 3; row++)
    {
        if (board[row][0] == symbol &&
            board[row][1] == symbol &&
            board[row][2] == symbol)
        {
            return true;
        }
    }

    for (int col = 0; col < 3; col++)
    {
        if (board[0][col] == symbol &&
            board[1][col] == symbol &&
            board[2][col] == symbol)
        {
            return true;
        }
    }

    if (board[0][0] == symbol &&
        board[1][1] == symbol &&
        board[2][2] == symbol)
    {
        return true;
    }

    if (board[0][2] == symbol &&
        board[1][1] == symbol &&
        board[2][0] == symbol)
    {
        return true;
    }

    return false;
}

bool InfinityTicTacToeBoard::update_board(const bgf::Move<char>& move)
{
    int row = move.get_x();
    int col = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(row, col))
    {
        return false;
    }

    if (symbol != 'X' && symbol != 'O')
    {
        return false;
    }

    if (board[row][col] != BLANK)
    {
        return false;
    }

    board[row][col] = symbol;
    move_order.emplace_back(row, col);
    n_moves++;

    if (has_three_in_a_row(symbol))
    {
        winning_symbol = symbol;
        return true;
    }

    if (move_order.size() > 6)
    {
        int oldest_row = move_order.front().first;
        int oldest_col = move_order.front().second;

        board[oldest_row][oldest_col] = BLANK;
        move_order.pop_front();
    }

    return true;
}

bool InfinityTicTacToeBoard::is_win(const bgf::Player<char>& player) const
{
    return winning_symbol == player.get_symbol();
}

bool InfinityTicTacToeBoard::is_lose(const bgf::Player<char>& player) const
{
    return false;
}

bool InfinityTicTacToeBoard::is_draw(const bgf::Player<char>& player) const
{    
    return false;
}

std::vector<bgf::Move<char>>
InfinityTicTacToeBoard::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;

    for (int row = 0; row < rows; row++)
    {
        for (int col = 0; col < columns; col++)
        {
            if (board[row][col] == BLANK)
            {
                moves.emplace_back(row, col, symbol);
            }
        }
    }

    return moves;
}


Infinity_UI::Infinity_UI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> Infinity_UI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            std::cout << "Smart AI is not available yet, using Random Computer.\n";
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> Infinity_UI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 2): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
