#include <iostream>
#include "BoardGame_Framework.h"
#include "BoardMemoryTicTac.h"

using namespace std;
TicBoard::TicBoard():bgf::Board<char>(3,3,BLANK){

}
bool TicBoard::update_board(const bgf::Move<char>& move){
    int x = move.get_x();
    int y = move.get_y();
    char Ticsymbol = move.get_symbol();
    if(!in_bounds(x,y)||board[x][y] != BLANK){
        return false;
    }
    board[x][y] = Ticsymbol;
    ++n_moves;
    return true;
}
bool TicBoard::is_win(const bgf::Player<char>& player)const {
    char c = player.get_symbol();
    for(int i = 0; i < 3;i++){
        if((board[i][0] == c && board[i][1] == c && board[i][2] == c )|| (board[0][i] == c && board[1][i] == c&& board[2][i] == c)){
            return true;
        }
    }
    return (board[0][0] == c && board[1][1] == c && board[2][2] == c) || (board[0][2] == c && board[1][1] == c&& board[2][0] == c);
}
bool TicBoard::is_draw(const bgf::Player<char>& player)const{
    char c = player.get_symbol();
    return n_moves == 9 && !is_win(player);
}
vector<bgf::Move<char>> TicBoard::get_valid_moves(char symbol) const{
    vector<bgf::Move<char>>move;
    for(int i = 0; i < 3;i++){
        for(int j = 0; j < 3;j++){
            if(board[i][j] == BLANK){
                move.emplace_back(i,j,symbol);

        }
    }

}
       return move;
}
    vector<vector<char>> TicBoard::get_display_matrix()const{
        vector<vector<char>>symbol = board;
        for(int i = 0; i < 3;i++){
            for(int j = 0;  j < 3;j++){
                if(symbol[i][j] != BLANK){
                    symbol[i][j] = '#';
                }
            }
        }
        return symbol;
    }
Memory_UI::Memory_UI ()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> Memory_UI ::setup_players() {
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

std::optional<bgf::Move<char>> Memory_UI ::get_human_move(const bgf::Player<char>& player) {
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

