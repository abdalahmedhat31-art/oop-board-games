#include "Four_in_a_row.h"
#include <algorithm>
#include <iostream>
#include <limits>

FourInARowBoard::FourInARowBoard() : bgf::Board<char>(6, 7, '.') {}

int FourInARowBoard::get_lowest_empty_row(int col) const {
    for (int r = rows - 1; r >= 0; r--) {
        if (board[r][col] == '.') return r;
    }
    return -1;
}

bool FourInARowBoard::update_board(const bgf::Move<char>& move) {
    int col = move.get_y();
    if (col < 0 || col >= columns) return false;

    int row = get_lowest_empty_row(col);
    if (row == -1) return false;

    board[row][col] = move.get_symbol();
    n_moves++;
    return true;
}

bool FourInARowBoard::undo_move(const bgf::Move<char>& move) {
    int col = move.get_y();
    if (col < 0 || col >= columns) return false;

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
        for (int c = 0; c < columns; c++) {
            if (board[r][c] != sym) continue;

            if (c + 3 < columns && board[r][c + 1] == sym && board[r][c + 2] == sym && board[r][c + 3] == sym)
                return true;
            if (r + 3 < rows && board[r + 1][c] == sym && board[r + 2][c] == sym && board[r + 3][c] == sym)
                return true;
            if (r + 3 < rows && c + 3 < columns && board[r + 1][c + 1] == sym && board[r + 2][c + 2] == sym && board[r + 3][c + 3] == sym)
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
    for (int c = 0; c < columns; c++) {
        int r = get_lowest_empty_row(c);
        if (r != -1) {
            moves.push_back(bgf::Move<char>(r, c, symbol));
        }
    }
    return moves;
}

int FourInARowMinimaxPlayer::evaluate_window(char a, char b, char c, char d, char target_symbol) const {
    int score {0};
    int count_sym {0};
    int count_empty {0};
    int count_opp {0};

    char opp = (target_symbol == 'X') ? 'O' : 'X';
    char cells[4] = {a, b, c, d};

    for (char ch : cells) {
        if (ch == target_symbol) count_sym++;
        else if (ch == '.') count_empty++;
        else if (ch == opp) count_opp++;
    }

    if (count_sym == 4) score += 1000;
    else if (count_sym == 3 && count_empty == 1) score += 10;
    else if (count_sym == 2 && count_empty == 2) score += 2;
    else if (count_opp == 3 && count_empty == 1) score -= 50;
    else if (count_opp == 2 && count_empty == 2) score -= 2;

    return score;
}

int FourInARowMinimaxPlayer::evaluate_board(bgf::Board<char>& sim_board) const {
    int score = 0;
    int r_max = sim_board.get_rows();
    int c_max = sim_board.get_columns();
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



std::array<std::shared_ptr<bgf::Player<char>>, 2> FourInARowConsoleUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;

    std::cout << "\n=== WELCOME TO FOUR-IN-A-ROW ===\n";
    players[0] = std::make_shared<bgf::Player<char>>("Player 1", 'X', bgf::PlayerType::HUMAN);

    std::cout << "\nChoose Player 2 ('O') type:\n";
    std::cout << "1. Human\n";
    std::cout << "2. Smart AI\n";
    std::cout << "3. Random Computer\n";
    std::cout << "Choice: ";

    int choice = 1;
    std::cin >> choice;

    if (choice == 2) {
        players[1] = std::make_shared<FourInARowMinimaxPlayer>("Smart AI", 'O');
    } else if (choice == 3) {
        players[1] = std::make_shared<bgf::RandomPlayer<char>>("Random Bot", 'O');
    } else {
        players[1] = std::make_shared<bgf::Player<char>>("Player 2", 'O', bgf::PlayerType::HUMAN);
    }

    std::cout << "\nDrop a piece by entering a column number (0 to 6).\n\n";
    return players;
}

std::optional<bgf::Move<char>> FourInARowConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int col;
    std::cout << player.get_name() << " (" << player.get_symbol() << "), choose column (0-6): ";
    if (!(std::cin >> col)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    if (col < 0 || col > 6) return std::nullopt;
    return bgf::Move<char>(0, col, player.get_symbol());
}