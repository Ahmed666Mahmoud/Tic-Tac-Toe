#include "Numerical.h"
#include <iostream>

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
