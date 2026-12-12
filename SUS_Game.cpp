#include "SUS_Game.h"
#include <cctype>
#include <iostream>
#include <limits>



SUSBoard::SUSBoard() : bgf::Board<char>(3, 3, BLANK) {}

int SUSBoard::count_sus(int x, int y, char letter) const {
    int count = 0;
    auto at = [&](int r, int c) {if (in_bounds(r, c)) {
        return board[r][c];
    }
    else {
        return BLANK;
    } };

    if (letter == 'S') {
        for (int dx = -1; dx <= 1; ++dx)
            for (int dy = -1; dy <= 1; ++dy) {
                if (dx == 0 && dy == 0) continue;
                if (at(x + dx, y + dy) == 'U' && at(x + 2 * dx, y + 2 * dy) == 'S')
                    ++count;
            }
    } 

    else {
        static const int dirs[4][2] = { {0,1}, {1,0}, {1,1}, {1,-1} };
        for (const auto& d : dirs)
            if (at(x - d[0], y - d[1]) == 'S' && at(x + d[0], y + d[1]) == 'S')
                ++count;
    }
    return count;
}

bool SUSBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char letter = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) return false;
    if (letter != 'S' && letter != 'U') return false;

    board[x][y] = letter;
    scores[n_moves % 2] += count_sus(x, y, letter);
    ++n_moves;
    return true;
}

bool SUSBoard::is_win(const bgf::Player<char>& player) const {
    int me = player_index(player.get_symbol());
    return n_moves == rows * columns && scores[me] > scores[1 - me];
}

bool SUSBoard::is_lose(const bgf::Player<char>& player) const {
    int me = player_index(player.get_symbol());
    return n_moves == rows * columns && scores[me] < scores[1 - me];
}

bool SUSBoard::is_draw(const bgf::Player<char>& player) const {
    int me = player_index(player.get_symbol());
    return n_moves == rows * columns && scores[me] == scores[1 - me];
}


std::vector<bgf::Move<char>> SUSBoard::get_valid_moves(char) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < columns; ++j)
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, 'S');
                moves.emplace_back(i, j, 'U');
            }
    return moves;
}


SUSConsoleUI::SUSConsoleUI(std::shared_ptr<SUSBoard> b)
    : bgf::ConsoleUI<char>(3), board(std::move(b)) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> SUSConsoleUI::setup_players()
{
    std::string name1 = prompt_player_name("Player 1");
    std::string name2 = prompt_player_name("Player 2");

    std::shared_ptr<bgf::Player<char>> player1;
    std::shared_ptr<bgf::Player<char>> player2;

    std::cout << "choose player 1 type\n";
    std::cout << "1. Human\n";
    std::cout << "2. Random Computer\n";
    int x;

    while (!(std::cin >> x) || (x != 1 && x != 2))
    {
        std::cout << "Invalid input!\n";

        std::cin.clear();
        std::cin.ignore(1000, '\n');

        std::cout << "Please enter a valid Number: ";
    }

    if (x == 1)
    {
        player1 = std::make_shared<bgf::Player<char>>(
            name1, '1', bgf::PlayerType::HUMAN
        );
    }
    else if (x == 2)
    {
        player1 = std::make_shared<bgf::RandomPlayer<char>>(name1, '1');
    }

    std::cout << std::endl;
    std::cout << "choose player 2 type\n";
    std::cout << "1. Human\n";
    std::cout << "2. Random Computer\n";
    int y;

    while (!(std::cin >> y) || (y != 1 && y != 2))
    {
        std::cout << "Invalid input!\n";

        std::cin.clear();
        std::cin.ignore(1000, '\n');

        std::cout << "Please enter a valid Number: ";
    }

    if (y == 1)
    {
        player2 = std::make_shared<bgf::Player<char>>(
            name2, '2', bgf::PlayerType::HUMAN
        );
    }
    else if (y == 2)
    {
        player2 = std::make_shared<bgf::RandomPlayer<char>>(name2, '2');
    }

    return { player1, player2 };
}

std::optional<bgf::Move<char>> SUSConsoleUI::get_human_move(const bgf::Player<char>& player) {
    std::cout << "\nScore -> Player 1: " << board->get_score(0)
        << " | Player 2: " << board->get_score(1) << "\n"
        << player.get_name() << ", enter row, column and letter (S/U): ";

    int x, y;
    char c;
    while (true) {
        if (std::cin >> x >> y >> c) {
            c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
            if (x >= 0 && x <= 2 && y >= 0 && y <= 2 && (c == 'S' || c == 'U'))
                break;
        }
        else {
            std::cin.clear();
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Example: 1 2 S : ";
    }
    return bgf::Move<char>(x, y, c);
}