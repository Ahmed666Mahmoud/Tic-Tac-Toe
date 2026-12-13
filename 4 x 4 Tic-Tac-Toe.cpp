#include "4 x 4 Tic-Tac-Toe.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include <cstdlib>

TicTacToe4x4Board::TicTacToe4x4Board()
    : bgf::Board<char>(4, 4, BLANK) {
        board[0][0] = 'O';
        board[0][1] = 'X';
        board[0][2] = 'O';
        board[0][3] = 'X';
        board[3][0] = 'X';
        board[3][1] = 'O';
        board[3][2] = 'X';
        board[3][3] = 'O';}

bool TicTacToe4x4Board::update_board(const bgf::Move<char>& move) {

if (!move.has_origin()){return false ;}
int x = move.get_x();
int y = move.get_y();
char sym = move.get_symbol();
int fx = *move.get_from_x();
int fy = *move.get_from_y();
if (!in_bounds(x, y) || board[x][y] != BLANK) {
    return false;
}

if (!in_bounds(fx, fy)) {
    return false;
}
if (board[fx][fy]!= sym){
    
    return false;
}
if (std::abs(x - fx) + std::abs(y - fy)!=1){return false;}
board[fx][fy] = BLANK;
board[x][y] = sym;
    ++n_moves;
    return true;

}





bool TicTacToe4x4Board::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    for (int i = 0; i < 4; ++i) {
        if ((board[i][0] == s && board[i][1] == s && board[i][2] == s ) || (board[i][1] == s && board[i][2] == s && board[i][3] == s ) ||
            (board[0][i] == s && board[1][i] == s && board[2][i] == s) || (board[1][i] == s && board[2][i] == s && board[3][i] == s) ) {
            return true;
        }
    }

    return (board[0][0] == s && board[1][1] == s && board[2][2] == s) ||
           (board[0][2] == s && board[1][1] == s && board[2][0] == s) || (board[1][1] == s && board[2][2] == s && board[3][3] == s)
        || (board[0][1] == s && board[1][2] == s && board[2][3] == s) || (board[1][0] == s && board[2][1] == s && board[3][2] == s)
        || (board[0][3] == s && board[1][2] == s && board[2][1] == s) || (board[1][2] == s && board[2][1] == s && board[3][0] == s)
        || (board[1][3] == s && board[2][2] == s && board[3][1] == s);
}

bool TicTacToe4x4Board::is_draw(const bgf::Player<char>& player) const {
    return false;
}

std::unique_ptr<bgf::Board<char>> TicTacToe4x4Board::clone() const {
    return std::make_unique<TicTacToe4x4Board>(*this);
}

std::vector<bgf::Move<char>> TicTacToe4x4Board::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == symbol) {
                if (in_bounds(i+1, j) && board[i+1][j] == BLANK){ moves.emplace_back(i+1, j, symbol, i, j);}
                 if (in_bounds(i-1, j) && board[i-1][j] == BLANK){ moves.emplace_back(i-1, j, symbol, i, j);}
                 if (in_bounds(i, j+1) && board[i][j+1] == BLANK){ moves.emplace_back(i, j+1, symbol, i, j);}
                 if (in_bounds(i, j-1) && board[i][j-1] == BLANK){ moves.emplace_back(i, j-1, symbol, i, j);}
                
            }
        }
    }
    return moves;
}
TicTacToe4x4UI::TicTacToe4x4UI()
    : bgf::ConsoleUI<char>(4) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> TicTacToe4x4UI::setup_players() {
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

std::optional<bgf::Move<char>> TicTacToe4x4UI::get_human_move(const bgf::Player<char>& player) {
    int x, y, fx, fy ;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter fx, fy, x and y (0 to 3): ";

    while (!(std::cin >> fx >> fy >> x >> y) || x < 0 || x > 3 || y < 0 || y > 3 || fx < 0 || fx > 3 || fy < 0 || fy > 3) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter four numbers between 0 and 3: ";
    }

     return bgf::Move<char>( x, y, player.get_symbol(), fx, fy );
}
