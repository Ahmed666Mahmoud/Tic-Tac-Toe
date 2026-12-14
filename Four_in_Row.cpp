#include "Four_in_Row.h"
#include <iostream>
#include <cctype>
#include <limits>
using namespace std;

FourBoard::FourBoard()
    : bgf::Board<char>(6, 7, BLANK)
{
}

bool FourBoard::update_board(const bgf::Move<char>& move)
{
    int col = move.get_y();
    char symbol = move.get_symbol();

    if (col < 0 || col >= columns)
        return false;

    if (symbol != 'X' && symbol != 'O')
        return false;

    if (board[0][col] != BLANK)
        return false;

    for (int row = rows - 1; row >= 0; row--)
    {
        if (board[row][col] == BLANK)
        {
            board[row][col] = symbol;
            n_moves++;
            return true;
        }
    }

    return false;
}

bool FourBoard::is_win(const bgf::Player<char>& player) const
{
    char symbol = player.get_symbol();

    int directions[4][2] =
    {
        {0, 1},
        {1, 0},
        {1, 1},
        {1, -1}
    };

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < columns; j++)
        {
            if (board[i][j] != symbol)
                continue;

            for (int d = 0; d < 4; d++)
            {
                int dx = directions[d][0];
                int dy = directions[d][1];

                int count = 1;

                for (int k = 1; k < 4; k++)
                {
                    int x = i + k * dx;
                    int y = j + k * dy;

                    if (in_bounds(x, y) && board[x][y] == symbol)
                        count++;
                    else
                        break;
                }

                if (count == 4)
                    return true;
            }
        }
    }

    return false;
}

bool FourBoard::is_lose(const bgf::Player<char>& player) const
{
    return false;
}

bool FourBoard::is_draw(const bgf::Player<char>& player) const
{
    return n_moves == rows * columns;
}

vector<bgf::Move<char>> FourBoard::get_valid_moves(char symbol) const
{
    vector<bgf::Move<char>> moves;

    for (int col = 0; col < columns; col++)
    {
        if (board[0][col] == BLANK)
        {
            moves.emplace_back(0, col, symbol);
        }
    }

    return moves;
}


// UI Constructor

FourConsoleUI::FourConsoleUI()
    : bgf::ConsoleUI<char>(3)
{
}

array<shared_ptr<bgf::Player<char>>, 2>
FourConsoleUI::setup_players()
{
    string name1 = prompt_player_name("Player 1");
    string name2 = prompt_player_name("Player 2");

    shared_ptr<bgf::Player<char>> player1;
    shared_ptr<bgf::Player<char>> player2;

    int x, y;

    cout << "Choose Player 1 type:\n";
    cout << "1. Human\n";
    cout << "2. Random Computer\n";

    while (!(cin >> x) || (x != 1 && x != 2))
    {
        cout << "Invalid input! Try again: ";
        cin.clear();
        cin.ignore(1000, '\n');
    }

    if (x == 1)
    {
        player1 = make_shared<bgf::Player<char>>(
            name1, 'X', bgf::PlayerType::HUMAN
        );
    }
    else
    {
        player1 = make_shared<bgf::RandomPlayer<char>>(
            name1, 'X'
        );
    }


    cout << "Choose Player 2 type:\n";
    cout << "1. Human\n";
    cout << "2. Random Computer\n";

    while (!(cin >> y) || (y != 1 && y != 2))
    {
        cout << "Invalid input! Try again: ";
        cin.clear();
        cin.ignore(1000, '\n');
    }

    if (y == 1)
    {
        player2 = make_shared<bgf::Player<char>>(
            name2, 'O', bgf::PlayerType::HUMAN
        );
    }
    else
    {
        player2 = make_shared<bgf::RandomPlayer<char>>(
            name2, 'O'
        );
    }

    return { player1, player2 };
}


// Get Human Move

optional<bgf::Move<char>>
FourConsoleUI::get_human_move(const bgf::Player<char>& player)
{
    int col;

    cout << player.get_name()
        << " (" << player.get_symbol()
        << "), choose column (0-6): ";

    while (!(cin >> col) || col < 0 || col > 6)
    {
        cout << "Invalid column! Try again: ";

        cin.clear();
        cin.ignore(1000, '\n');
    }

    return bgf::Move<char>(0, col, player.get_symbol());
}