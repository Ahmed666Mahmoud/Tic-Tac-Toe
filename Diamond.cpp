#include "Diamond.h"


int DR[4] = {0, 1, 1, 1};
int DC[4] = {1, 0, 1, -1};

DiamondBoard::DiamondBoard() : bgf::Board<char>(SIZE, SIZE, BLANK)
{
    for (int r = 0; r < rows; ++r)
        {
        for (int c = 0; c < columns; ++c)
        {
            if (!is_playable(r, c))
            {
                board[r][c] = BLOCKED;
            }
        }
    }
}

bool DiamondBoard::is_playable(int r, int c) const
{
    return (in_bounds(r, c) && (std::abs(r - CENTER) + std::abs(c - CENTER) <= CENTER));
}

std::vector<DiamondBoard::LineMatch> DiamondBoard::find_lines_of_length(char sym, int length) const
{
    std::vector<LineMatch> matches;

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (!is_playable(r, c) || board[r][c] != sym) continue;

            for (int dir = 0; dir < 4; ++dir)
            {
                int prev_r = r - DR[dir];
                int prev_c = c - DC[dir];
                if (is_playable(prev_r, prev_c) && board[prev_r][prev_c] == sym)
                {
                    continue;
                }
                std::vector<std::pair<int, int>> run;
                int cur_r = r;
                int cur_c = c;
                while (is_playable(cur_r, cur_c) && board[cur_r][cur_c] == sym)
                {
                    run.emplace_back(cur_r, cur_c);
                    cur_r += DR[dir];
                    cur_c += DC[dir];
                }
                if (static_cast<int>(run.size()) >= length)
                {
                    for (int start = 0; start + length <= static_cast<int>(run.size()); ++start)
                    {
                        std::vector<std::pair<int, int>> window(run.begin() + start,run.begin() + start + length);
                        matches.push_back({dir, std::move(window)});
                    }
                }
            }
        }
    }

    return matches;
}

bool DiamondBoard::has_winning_pair(char sym) const {
    auto lines3 = find_lines_of_length(sym, 3);
    auto lines4 = find_lines_of_length(sym, 4);

    for (const auto& l3 : lines3) {
        for (const auto& l4 : lines4) {
            if (l3.dir_idx == l4.dir_idx) continue;

            int shared = 0;
            for (const auto& cell3 : l3.cells) {
                for (const auto& cell4 : l4.cells) {
                    if (cell3 == cell4) {
                        ++shared;
                    }
                }
            }

            if (shared <= 1) {
                return true;
            }
        }
    }
    return false;
}



bool DiamondBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!is_playable(x, y) || !in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool DiamondBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool DiamondBoard::is_win(const bgf::Player<char>& player) const {
    return has_winning_pair(player.get_symbol());
}


bool DiamondBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 25 && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> DiamondBoard::clone() const {
    return std::make_unique<DiamondBoard>(*this);
}


std::vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(25);
    for (int r = 0; r < rows; ++r)
    {
        for (int c = 0; c < columns; ++c)
        {
            if (is_playable(r, c) && board[r][c] == BLANK)
            {
                moves.emplace_back(r, c, symbol);
            }
        }
    }
    return moves;
}


DiamondMinimaxPlayer::DiamondMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

char DiamondMinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

int DiamondMinimaxPlayer::evaluate_board(const DiamondBoard& sim_board) const {
    char opp = opponent_symbol();
    int score = 0;

    auto lines3_self = sim_board.find_lines_of_length(this->symbol, 3);
    auto lines4_self = sim_board.find_lines_of_length(this->symbol, 4);
    auto lines3_opp  = sim_board.find_lines_of_length(opp, 3);
    auto lines4_opp  = sim_board.find_lines_of_length(opp, 4);

    score += static_cast<int>(lines3_self.size()) * 15;
    score += static_cast<int>(lines4_self.size()) * 40;
    score -= static_cast<int>(lines3_opp.size()) * 15;
    score -= static_cast<int>(lines4_opp.size()) * 40;

    if (sim_board.has_winning_pair(this->symbol)) {
        score += 250;
    }
    if (sim_board.has_winning_pair(opp)) {
        score -= 250;
    }

    return score;
}

int DiamondMinimaxPlayer::minimax(
    DiamondBoard& sim_board,
    int depth,
    int alpha,
    int beta,
    bool is_maximizing
) const {
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_win(self_probe)) {
        return 100000 - depth;
    }
    if (sim_board.is_win(opp_probe)) {
        return -100000 + depth;
    }
    if (sim_board.is_draw(self_probe)) {
        return 0;
    }
    if (depth >= MAX_DEPTH) {
        return evaluate_board(sim_board);
    }

    if (is_maximizing) {
        int best_score = std::numeric_limits<int>::min();
        auto moves = sim_board.get_valid_moves(this->symbol);
        if (moves.empty()) {
            return evaluate_board(sim_board);
        }

        for (const auto& move : moves) {
            if (!sim_board.update_board(move)) continue;
            int score = minimax(sim_board, depth + 1, alpha, beta, false);
            sim_board.undo_move(move);

            best_score = std::max(best_score, score);
            alpha = std::max(alpha, best_score);
            if (beta <= alpha) {
                break;
            }
        }
        return best_score;
    } else {
        int best_score = std::numeric_limits<int>::max();
        auto moves = sim_board.get_valid_moves(opponent_symbol());
        if (moves.empty()) {
            return evaluate_board(sim_board);
        }

        for (const auto& move : moves) {
            if (!sim_board.update_board(move)) continue;
            int score = minimax(sim_board, depth + 1, alpha, beta, true);
            sim_board.undo_move(move);

            best_score = std::min(best_score, score);
            beta = std::min(beta, best_score);
            if (beta <= alpha) {
                break;
            }
        }
        return best_score;
    }
}

std::optional<bgf::Move<char>> DiamondMinimaxPlayer::choose_move() {
    const bgf::Board<char>* base_ptr = this->get_board_ptr();
    const auto* diamond_ptr = dynamic_cast<const DiamondBoard*>(base_ptr);
    if (!diamond_ptr) {
        return std::nullopt;
    }

    std::unique_ptr<bgf::Board<char>> cloned = diamond_ptr->clone();
    auto* sim_board = dynamic_cast<DiamondBoard*>(cloned.get());
    if (!sim_board) {
        return std::nullopt;
    }

    auto candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) {
        return std::nullopt;
    }

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = candidates.front();
    int alpha = std::numeric_limits<int>::min();
    int beta = std::numeric_limits<int>::max();

    for (const auto& move : candidates) {
        if (!sim_board->update_board(move)) continue;
        int score = minimax(*sim_board, 0, alpha, beta, false);
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
        alpha = std::max(alpha, best_score);
    }

    return best_move;
}




DiamondConsoleUI::DiamondConsoleUI()
    : bgf::ConsoleUI<char>(7) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> DiamondConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<DiamondMinimaxPlayer>(name, symbol);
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

std::optional<bgf::Move<char>> DiamondConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 6): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 6 || y < 0 || y > 6) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 6: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
