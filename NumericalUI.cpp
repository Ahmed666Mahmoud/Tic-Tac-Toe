#include "NumericalUI.h"

std::array<std::shared_ptr<bgf::Player<int>>, 2>
NumericalUI::setup_players()
{
    std::string name1 = prompt_player_name("Player 1");
    std::string name2 = prompt_player_name("Player 2");

    auto player1 = std::make_shared<bgf::Player<int>>(
        name1, 1, bgf::PlayerType::HUMAN
    );

    auto player2 = std::make_shared<bgf::Player<int>>(
        name2, 2, bgf::PlayerType::HUMAN
    );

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