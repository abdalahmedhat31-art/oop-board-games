#include "FourInARow_Game.h"
#include <algorithm>

FourInARowBoard::FourInARowBoard() : bgf::Board<char>(6, 7, '.') {}

int FourInARowBoard::get_lowest_empty_row(int col) const {
    for (int r = rows - 1; r >= 0; r--) {
        if (board[r][col] == '.') return r;
    }
    return -1;
}

bool FourInARowBoard::update_board(const bgf::Move<char>& move) {
    int col = move.get_y();
    if (col < 0 || col >= cols) return false;

    int row = get_lowest_empty_row(col);
    if (row == -1) return false;

    board[row][col] = move.get_symbol();
    n_moves++;
    return true;
}

bool FourInARowBoard::undo_move(const bgf::Move<char>& move) {
    int col = move.get_y();
    if (col < 0 || col >= cols) return false;

    for (int r = 0; r < rows; r++) {
        if (board[r][col] != '.') {
            board[r][col] = '.';
            n_moves--;
            return true;
        }
    }
    return false;
}

bool FourInARowBoard::is_win(const bgf::Player<char>& player) const {
    char sym = player.get_symbol();

    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            if (board[r][c] != sym) continue;

            if (c + 3 < cols && board[r][c + 1] == sym && board[r][c + 2] == sym && board[r][c + 3] == sym)
                return true;
            if (r + 3 < rows && board[r + 1][c] == sym && board[r + 2][c] == sym && board[r + 3][c] == sym)
                return true;
            if (r + 3 < rows && c + 3 < cols && board[r + 1][c + 1] == sym && board[r + 2][c + 2] == sym && board[r + 3][c + 3] == sym)
                return true;
            if (r + 3 < rows && c - 3 >= 0 && board[r + 1][c - 1] == sym && board[r + 2][c - 2] == sym && board[r + 3][c - 3] == sym)
                return true;
        }
    }
    return false;
}

bool FourInARowBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 42 && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> FourInARowBoard::clone() const {
    return std::make_unique<FourInARowBoard>(*this);
}

std::vector<bgf::Move<char>> FourInARowBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int c = 0; c < cols; c++) {
        int r = get_lowest_empty_row(c);
        if (r != -1) {
            moves.push_back(bgf::Move<char>(r, c, symbol));
        }
    }
    return moves;
}

int FourInARowBoard::evaluate_window(char a, char b, char c, char d, char symbol) const {
    int score = 0;
    int count_sym = 0;
    int count_empty = 0;
    int count_opp = 0;

    char opp = (symbol == 'X') ? 'O' : 'X';
    char cells[4] = { a, b, c, d };

    for (char ch : cells) {
        if (ch == symbol) count_sym++;
        else if (ch == '.') count_empty++;
        else if (ch == opp) count_opp++;
    }

    if (count_sym == 4) score += 1000;
    else if (count_sym == 3 && count_empty == 1) score += 10;
    else if (count_sym == 2 && count_empty == 2) score += 2;
    else if (count_opp == 3 && count_empty == 1) score -= 50;

    return score;
}

int FourInARowMinimaxPlayer::evaluate_board(bgf::Board<char>& sim_board) const {
    int score = 0;
    int r_max = sim_board.get_rows();
    int c_max = sim_board.get_cols();
    char opp = opponent_symbol();

    auto get_cell = [&](int r, int c) { return sim_board.get_cell(r, c); };

    for (int r = 0; r < r_max; r++) {
        for (int c = 0; c < c_max; c++) {
            char sym = (symbol == 'X') ? 'X' : 'O';
            if (c + 3 < c_max) {
                char a = get_cell(r, c), b = get_cell(r, c + 1), cc = get_cell(r, c + 2), d = get_cell(r, c + 3);
                score += evaluate_window(a, b, cc, d, symbol);
            }
            if (r + 3 < r_max) {
                char a = get_cell(r, c), b = get_cell(r + 1, c), cc = get_cell(r + 2, c), d = get_cell(r + 3, c);
                score += evaluate_window(a, b, cc, d, symbol);
            }
            if (r + 3 < r_max && c + 3 < c_max) {
                char a = get_cell(r, c), b = get_cell(r + 1, c + 1), cc = get_cell(r + 2, c + 2), d = get_cell(r + 3, c + 3);
                score += evaluate_window(a, b, cc, d, symbol);
            }
            if (r + 3 < r_max && c - 3 >= 0) {
                char a = get_cell(r, c), b = get_cell(r + 1, c - 1), cc = get_cell(r + 2, c - 2), d = get_cell(r + 3, c - 3);
                score += evaluate_window(a, b, cc, d, symbol);
            }
        }
    }
    (void)opp;
    return score;
}

FourInARowMinimaxPlayer::FourInARowMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {}

char FourInARowMinimaxPlayer::opponent_symbol() const {
    return (symbol == 'X') ? 'O' : 'X';
}

std::optional<bgf::Move<char>> FourInARowMinimaxPlayer::choose_move() {
    const bgf::Board<char>* real_board = get_board_ptr();
    if (!real_board) return std::nullopt;

    auto sim_board = real_board->clone();
    auto moves = sim_board->get_valid_moves(symbol);
    if (moves.empty()) return std::nullopt;

    int best_score = -100000;
    bgf::Move<char> best_move = moves[0];
    int max_depth = 5;

    for (const auto& move : moves) {
        sim_board->update_board(move);
        int score = minimax(*sim_board, 0, max_depth, false);
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }
    return best_move;
}

int FourInARowMinimaxPlayer::minimax(bgf::Board<char>& sim_board, int depth, int max_depth, bool is_maximizing) const {
    bgf::Player<char> ai_player("AI", symbol, bgf::PlayerType::AI);
    bgf::Player<char> human_player("Human", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_win(ai_player)) return 100000 - depth;
    if (sim_board.is_win(human_player)) return -100000 + depth;
    if (sim_board.is_draw(ai_player)) return 0;
    if (depth >= max_depth) return evaluate_board(sim_board);

    if (is_maximizing) {
        int max_eval = -100000;
        auto moves = sim_board.get_valid_moves(symbol);
        for (const auto& move : moves) {
            sim_board.update_board(move);
            int eval = minimax(sim_board, depth + 1, max_depth, false);
            sim_board.undo_move(move);
            max_eval = std::max(max_eval, eval);
        }
        return max_eval;
    } else {
        int min_eval = 100000;
        auto moves = sim_board.get_valid_moves(opponent_symbol());
        for (const auto& move : moves) {
            sim_board.update_board(move);
            int eval = minimax(sim_board, depth + 1, max_depth, true);
            sim_board.undo_move(move);
            min_eval = std::min(min_eval, eval);
        }
        return min_eval;
    }
}
