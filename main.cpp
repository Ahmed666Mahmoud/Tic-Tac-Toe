#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "Numerical.h"
#include "MemoryTicTacToe.h"
#include "Inverse.h"
#include "Diamond.h"
#include <iostream>
#include "SUS_Game.h"
#include "Four_in_Row.h"
#include "Infinity.h"
#include "4-Letter_Game.h"
#include "5X5TicTac.h"
#include "4 x 4 Tic-Tac-Toe.h"
#include "Pyramid Tic-Tac-Toe.h"

void play_Infinity(){
auto board = std::make_shared<InfinityTicTacToeBoard>();
auto ui = std::make_shared<Infinity_UI>();
auto players = ui->setup_players();
bgf::GameEngine<char>game(board, players, ui);
game.run();
}
void play_SUS() {
    auto board = std::make_shared<SUSBoard>();
    auto ui = std::make_shared<SUSConsoleUI>(board);

    auto players = ui->setup_players();
    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();

    std::cout << "Final score -> Player 1: " << board->get_score(0)
        << " | Player 2: " << board->get_score(1) << "\n";
}
void play_Four_in_Row() {
    auto board = std::make_shared<FourBoard>();

    auto ui = std::make_shared<FourConsoleUI>();

    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);

    game.run();
}



void play_xo() {
    auto ui = std::make_shared<XOConsoleUI>();
    auto board = std::make_shared<XOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_numerical()
{
    auto ui = std::make_shared<NumericalUI>();
    auto board = std::make_shared<NumericalBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<int> game(board, players, ui);
    game.run();
}

void play_memory() {
    auto ui = std::make_shared<Memory_UI>();
    auto board = std::make_shared<TicBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_inverse() {
    auto ui = std::make_shared<InverseConsoleUI>();
    auto board = std::make_shared<InverseBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_diamond() {
    auto ui = std::make_shared<DiamondConsoleUI>();
    auto board = std::make_shared<DiamondBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_WordTic() {
    auto ui = std::make_shared<WordTicConsole>();
    auto board = std::make_shared<WordTic>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_5X5Tic() {
    auto ui = std::make_shared< Tic5X5Console>();
    auto board = std::make_shared<Tic5X5>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_4x4Tic() {
    auto ui = std::make_shared<TicTacToe4x4UI>();
    auto board = std::make_shared<TicTacToe4x4Board>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
    
    void play_PyramidTic() {
    auto ui = std::make_shared<Pyramid_Tic_Tac_Toe_UI>();
    auto board = std::make_shared<Pyramid_Tic_Tac_Toe_Board>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
    }


int main() {
    while (true) {
        std::cout << "\n==============================\n"
            << "   FCAI Board Games Menu\n"
            << "==============================\n"
            << "1. Classic X-O (3x3)\n"
            << "2. Numerical Tic Tac Toe\n"
            << "3. Memory Tic Tac Toe\n"
            << "4. Inverse Tic Tac Toe\n"
            << "5. Diamond Tic Tac Toe\n"
            << "6. SUS Game\n"
            << "7. Four in Row Game\n"
            <<"8. Word Tic Tac Toe\n"
            <<"9. 5 x 5 Tic Tac Toe\n"
            <<"10. Infinity Tic Tac Toe\n"
            <<"11. 4 x 4 Tic Tac Toe\n"
            <<"12. Pyramid Tic Tac Toe\n"

            << "0. Exit\n"
            << "Choose a game: ";

        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0) break;

        switch (choice) {
        case 1:
            play_xo();
            break;
        case 2:
            play_numerical();
            break;
        case 3:
            play_memory();
            break;
        case 4:
            play_inverse();
            break;
        case 5:
            play_diamond();
            break;
        case 6:
            play_SUS();
            break;
        case 7:
            play_Four_in_Row();
            break;
        case 8:
            play_WordTic();
            break;
        case 9:
            play_5X5Tic();
            break;
        case 10:     
            play_Infinity();
            break;
        case 11:     
            play_4x4Tic();
            break;
        case 12:     
            play_PyramidTic();
            break;
            
                
        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}
