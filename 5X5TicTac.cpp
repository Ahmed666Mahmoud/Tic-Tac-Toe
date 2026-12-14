#include"Headof55Tictac.h"
using namespace std;
Tic5X5::Tic5X5():bgf::Board<char>(5,5,BLANK){

}
bool Tic5X5::update_board(const bgf::Move<char>& move){
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();
    if(!in_bounds(x,y)||board[x][y] != BLANK){
        return false;
    }
    board[x][y] = sym;
    n_moves++;
    return true;
}
bool Tic5X5::is_win(const bgf::Player<char>& player)const{
    int X = 0;
    int O = 0;

    char c = player.get_symbol();
    if(n_moves == 24){

        for(int i = 0; i < 5;i++){
            for(int j = 0; j <= 2;j++){
                if(board[i][j] == board[i][j+1] && board[i][j+1]== board[i][j+2]){
                    if(board[i][j] == 'X'){
                        X += 1;
                    }else if(board[i][j] =='O' ){
                        O+=1;
                    }
                }
            }
        }
        for(int i = 0; i < 5;i++){
            for(int j = 0; j <= 2;j++){
                if(board[j][i] == board[j + 1][i] && board[j+1][i]== board[j+2][i]){
                    if(board[j][i] == 'X'){
                        X += 1;
                    }else if(board[j][i] =='O' ){
                        O+=1;
                    }
                }
            }
        }
        for(int i = 0; i <= 2;i++){
            for(int j = 0; j <= 2;j++){
                if(board[i][j] == board[i+1][j+1]&&board[i+1][j+1] == board[i+2][j+2]){
                    if(board[i][j] == 'X'){
                        X+=1;

                    }else if(board[i][j] == 'O'){
                        O++;
                    }
            }

        }
        }
            for(int i = 0; i<=2;i++){
            for(int j = 2; j <= 4;j++){
                    if(board[i][j] == board[i+1][j-1]&&board[i+1][j-1] == board[i+2][j-2]){
                        if(board[i][j] == 'X'){
                            X+=1;

                        }else if(board[i][j] == 'O'){
                            O++;
                        }
                    }

                }


    }
            if(c == 'X' && X > O){
                return true;
            }else if(c == 'O' && O > X){
                return true;
            }else{
                return false;
            }

}
    return false;
}
bool Tic5X5::is_draw(const bgf::Player<char>& player)const{
    return n_moves == 24 && !is_win(player)&&!is_lose(player);
}
bool Tic5X5::is_lose(const bgf::Player<char>& player)const{
    int X = 0;
    int O = 0;

    char c = player.get_symbol();
    if(n_moves == 24){

        for(int i = 0; i < 5;i++){
            for(int j = 0; j <= 2;j++){
                if(board[i][j] == board[i][j+1] && board[i][j+1]== board[i][j+2]){
                    if(board[i][j] == 'X'){
                        X += 1;
                    }else if(board[i][j] =='O' ){
                        O+=1;
                    }
                }
            }
        }
        for(int i = 0; i < 5;i++){
            for(int j = 0; j <= 2;j++){
                if(board[j][i] == board[j + 1][i] && board[j+1][i]== board[j+2][i]){
                    if(board[j][i] == 'X'){
                        X += 1;
                    }else if(board[j][i] =='O' ){
                        O+=1;
                    }
                }
            }
        }
        for(int i = 0; i <= 2;i++){
            for(int j = 0; j <= 2;j++){
                if(board[i][j] == board[i+1][j+1]&&board[i+1][j+1] == board[i+2][j+2]){
                    if(board[i][j] == 'X'){
                        X+=1;

                    }else if(board[i][j] == 'O'){
                        O++;
                    }
                }

            }
        }
        for(int i = 0; i<=2;i++){
            for(int j = 2; j <= 4;j++){
                if(board[i][j] == board[i+1][j-1]&&board[i+1][j-1] == board[i+2][j-2]){
                    if(board[i][j] == 'X'){
                        X+=1;

                    }else if(board[i][j] == 'O'){
                        O++;
                    }
                }

            }


        }
        if(c == 'X' && O > X){
            return true;
        }else if(c == 'O' && X > O){
            return true;
        }else{
            return false;
        }

    }
    return false;
}

vector<bgf::Move<char>>Tic5X5::get_valid_moves(char symbol)const{
    vector<bgf::Move<char>>moves;

    for(int i=0; i < rows;i++){
        for(int j = 0; j < columns;j++){
            if(board[i][j] == BLANK){
                moves.push_back(bgf::Move<char>(i,j,symbol));
            }
        }
    }
    return moves;
}


Tic5X5Console::Tic5X5Console():bgf::ConsoleUI<char>(5){

}
array<shared_ptr<bgf::Player<char>>, 2> Tic5X5Console::setup_players() {
    auto create_player = [this](const string& label, char symbol) -> shared_ptr<bgf::Player<char>> {
       string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);
        while(type == bgf::PlayerType::AI){
            cout << "AI not provided in this Game please choose again\n";
            type = prompt_player_type(label);
        }

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

optional<bgf::Move<char>> Tic5X5Console::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), enter x and y (0 to 4): ";

    while (!(cin >> x >> y) || x < 0 || x > 4 || y < 0 || y > 4) {
       cin.clear();
       cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Please enter two numbers between 0 and 4: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
