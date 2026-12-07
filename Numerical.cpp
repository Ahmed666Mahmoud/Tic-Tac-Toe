#include "Numerical.h"

NumericalBoard::NumericalBoard(): bgf::Board<int>(3, 3, BLANK){
}

bool NumericalBoard::update_board(const bgf::Move<int> &move)
{
    int x = move.get_x();
    int y = move.get_y();
    int num = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK || num < 1 or num > 9 || used[num] || n_moves % 2 == num % 2)
    {
        return false;
    }

    board[x][y] = num;
    ++n_moves;
    used[num] = true;
    return true;
}

bool NumericalBoard::is_win(const bgf::Player<int> &player) const
{
    for (int i = 0; i < 3; i++)
    {
        if (((board[i][0] + board[i][1] + board[i][2] == 15) && board[i][0] != 0 && board[i][1] != 0 && board[i][2] != 0)
            || ((board[0][i] + board[1][i] + board[2][i] == 15) && board[0][i] != 0 && board[1][i] != 0  && board[2][i] != 0))
        {
            return true;
        }
    }
    return ((board[0][0] + board[1][1] + board[2][2] == 15) && board[0][0] != 0 && board[1][1] != 0 && board[2][2] != 0)
            || ((board[0][2] + board[1][1] + board[2][0] == 15) && board[0][2] != 0 && board[1][1] != 0 && board[2][0] != 0);
}

bool NumericalBoard::is_draw(const bgf::Player<int> &player) const
{
    return n_moves == 9 && !is_win(player);
}

std::vector<bgf::Move<int>> NumericalBoard::get_valid_moves(int symbol) const
{
    std::vector<bgf::Move<int>> moves;
    moves.reserve(9 - n_moves);

    for (int i = 0; i < rows; ++i)
    {
        for (int j = 0; j < columns; ++j)
        {
            if (board[i][j] == BLANK)
            {
                for (int d = 1; d <= 9; ++d)
                {
                    if (!used[d] && (d % 2 == symbol % 2))
                    {
                        moves.emplace_back(i,j,d);
                    }
                }
            }
        }
    }
    return moves;
}

std::array<std::shared_ptr<bgf::Player<int>>, 2>
NumericalUI::setup_players()
{
    std::string name1 = prompt_player_name("Player 1");
    std::string name2 = prompt_player_name("Player 2");

    std::shared_ptr<bgf::Player<int>> player1;
    std::shared_ptr<bgf::Player<int>> player2;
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

    if (x==1)
    {
        player1 = std::make_shared<bgf::Player<int>>(
            name1, 1, bgf::PlayerType::HUMAN
        );



    }

    else if (x==2)
    {
        player1 = std::make_shared<bgf::RandomPlayer<int>>(name1, 1);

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
    if (y==1) {
        player2 = std::make_shared<bgf::Player<int>>(
            name2, 2, bgf::PlayerType::HUMAN
        );

    }
    else if (y==2) {
        player2 = std::make_shared<bgf::RandomPlayer<int>>(name2, 2);

    }
    return { player1, player2 };
}


std::optional<bgf::Move<int>>
NumericalUI::get_human_move(const bgf::Player<int>& player)
{
    std::cout << player.get_name() << ", enter your move:\n";

    int row;
    std::cout << "Please enter row: ";

    while (!(std::cin >> row))
    {
        std::cout << "Invalid input!\n";

        std::cin.clear();
        std::cin.ignore(1000, '\n');

        std::cout << "Please enter a valid row: ";
    }

    int column;
    std::cout << "Enter column Number:\n";

    while (!(std::cin >> column))
    {
        std::cout << "Invalid input!\n";

        std::cin.clear();
        std::cin.ignore(1000, '\n');

        std::cout << "Please enter a valid column: ";
    }

    int number;
    std::cout << "Enter the number you chose:\n";

    while (!(std::cin >> number))
    {
        std::cout << "Invalid input!\n";

        std::cin.clear();
        std::cin.ignore(1000, '\n');

        std::cout << "Please enter a valid number: ";
    }

    bgf::Move<int> move(row, column, number);

    return move;
}

