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


