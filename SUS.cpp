#include "SUS.h"
#include <algorithm>
#include <iostream>
#include <limits>

SUSBoard::SUSBoard() : bgf::Board<char>(3, 3, '.') {}

bool SUSBoard::is_sus(char a, char b, char c) const {
    return (a == 'S' && b == 'U' && c == 'S');
}

int SUSBoard::count_sus_through_cell(int x, int y) const {
    int count {0};

    if (y == 0 && is_sus(board[x][0], board[x][1], board[x][2])) count++;
    if (y == 1 && is_sus(board[x][0], board[x][1], board[x][2])) count++;
    if (y == 2 && is_sus(board[x][0], board[x][1], board[x][2])) count++;

    if (x == 0 && is_sus(board[0][y], board[1][y], board[2][y])) count++;
    if (x == 1 && is_sus(board[0][y], board[1][y], board[2][y])) count++;
    if (x == 2 && is_sus(board[0][y], board[1][y], board[2][y])) count++;

    if (x == y) {
        if (is_sus(board[0][0], board[1][1], board[2][2])) count++;
    }
    if (x + y == 2) {
        if (is_sus(board[0][2], board[1][1], board[2][0])) count++;
    }

    return count;
}

bool SUSBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != '.') return false;
    if (n_moves % 2 == 0 && symbol != 'S') return false;
    if (n_moves % 2 == 1 && symbol != 'U') return false;

    board[x][y] = symbol;
    int gained = count_sus_through_cell(x, y);

    if (symbol == 'S') score_S += gained;
    else score_U += gained;

    n_moves++;
    return true;
}

bool SUSBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char symbol = board[x][y];

    if (symbol == '.') return false;

    int lost = count_sus_through_cell(x, y);
    if (symbol == 'S') score_S -= lost;
    else score_U -= lost;

    board[x][y] = '.';
    n_moves--;
    return true;
}

bool SUSBoard::is_win(const bgf::Player<char>& player) const {
    if (n_moves < 9) return false;

    if (player.get_symbol() == 'S') return score_S > score_U;
    else return score_U > score_S;
}

bool SUSBoard::is_draw(const bgf::Player<char>& player) const {
    (void)player;
    if (n_moves < 9) return false;
    return score_S == score_U;
}

std::unique_ptr<bgf::Board<char>> SUSBoard::clone() const {
    return std::make_unique<SUSBoard>(*this);
}

std::vector<bgf::Move<char>> SUSBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == '.') {
                moves.push_back(bgf::Move<char>(i, j, symbol));
            }
        }
    }
    return moves;
}

SUSMinimaxPlayer::SUSMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {}

char SUSMinimaxPlayer::opponent_symbol() const {
    return (symbol == 'S') ? 'U' : 'S';
}

std::optional<bgf::Move<char>> SUSMinimaxPlayer::choose_move() {
    const bgf::Board<char>* real_board = get_board_ptr();
    if (!real_board) return std::nullopt;

    auto sim_board = real_board->clone();
    auto moves = sim_board->get_valid_moves(symbol);
    if (moves.empty()) return std::nullopt;

    int best_score {-1000};
    bgf::Move<char> best_move = moves[0];

    for (const auto& move : moves) {
        sim_board->update_board(move);
        int score = minimax(*sim_board, 0, false);
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }
    return best_move;
}

int SUSMinimaxPlayer::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const {
    bgf::Player<char> ai_player{"AI", symbol, bgf::PlayerType::AI};
    bgf::Player<char> human_player{"Human", opponent_symbol(), bgf::PlayerType::HUMAN};

    if (sim_board.is_win(ai_player)) return 10 - depth;
    if (sim_board.is_win(human_player)) return depth - 10;
    if (sim_board.is_draw(ai_player)) return 0;

    if (is_maximizing) {
        int max_eval {-1000};
        auto moves = sim_board.get_valid_moves(symbol);
        for (const auto& move : moves) {
            sim_board.update_board(move);
            int eval = minimax(sim_board, depth + 1, false);
            sim_board.undo_move(move);
            max_eval = std::max(max_eval, eval);
        }
        return max_eval;
    } else {
        int min_eval {1000};
        auto moves = sim_board.get_valid_moves(opponent_symbol());
        for (const auto& move : moves) {
            sim_board.update_board(move);
            int eval = minimax(sim_board, depth + 1, true);
            sim_board.undo_move(move);
            min_eval = std::min(min_eval, eval);
        }
        return min_eval;
    }
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> SUSConsoleUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;

    std::cout << "\n=== WELCOME TO SUS ===\n";
    std::cout << "Player 1 is always 'S'.\n";
    players[0] = std::make_shared<bgf::Player<char>>("Player 1", 'S', bgf::PlayerType::HUMAN);

    std::cout << "\nChoose Player 2 ('U') type:\n";
    std::cout << "1. Human\n";
    std::cout << "2. Smart AI\n";
    std::cout << "3. Random Computer\n";
    std::cout << "Choice: ";

    int choice {1};
    if (!(std::cin >> choice)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        choice = 1;
    }

    if (choice == 2) {
        players[1] = std::make_shared<SUSMinimaxPlayer>("Smart AI", 'U');
    } else if (choice == 3) {
        players[1] = std::make_shared<bgf::RandomPlayer<char>>("Random Bot", 'U');
    } else {
        players[1] = std::make_shared<bgf::Player<char>>("Player 2", 'U', bgf::PlayerType::HUMAN);
    }

    std::cout << "\nGame starting!\n\n";
    return players;
}

std::optional<bgf::Move<char>> SUSConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int r {};
    int c {};
    std::cout << player.get_name() << " (" << player.get_symbol() << "), enter row and column (0-2): ";
    if (!(std::cin >> r >> c)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>{r, c, player.get_symbol()};
}