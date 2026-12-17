#include "Four_Game.h"
#include <iostream>
#include <limits>

// ==================== FourBoard ====================

FourBoard::FourBoard()
    : bgf::Board<char>(4, 4, BLANK) {
    // Starting positions (as in the task picture)
    board[0] = { 'O', 'X', 'O', 'X' };
    board[3] = { 'X', 'O', 'X', 'O' };
}

// Move a token from (from_x, from_y) to an adjacent empty cell (x, y)
bool FourBoard::update_board(const bgf::Move<char>& move) {
    if (!move.has_origin()) return false;

    int fx = *move.get_from_x();
    int fy = *move.get_from_y();
    int tx = move.get_x();
    int ty = move.get_y();

    if (!in_bounds(fx, fy) || !in_bounds(tx, ty)) return false;
    if (board[fx][fy] != move.get_symbol()) return false;  // must be your own token
    if (board[tx][ty] != BLANK) return false;              // target must be empty
    if ((fx - tx) * (fx - tx) + (fy - ty) * (fy - ty) != 1) return false; // 1 step, no diagonal

    board[tx][ty] = move.get_symbol();
    board[fx][fy] = BLANK;
    ++n_moves;
    return true;
}

// Three in a row (horizontal, vertical, or diagonal)
bool FourBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();
    int dirs[4][2] = { {0, 1}, {1, 0}, {1, 1}, {1, -1} };

    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            for (auto& d : dirs) {
                bool ok = true;
                for (int k = 0; k < 3; ++k) {
                    int x = i + d[0] * k;
                    int y = j + d[1] * k;
                    if (!in_bounds(x, y) || board[x][y] != s) {
                        ok = false;
                        break;
                    }
                }
                if (ok) return true;
            }
        }
    }
    return false;
}

// The task defines no draw rule
bool FourBoard::is_draw(const bgf::Player<char>&) const {
    return false;
}

// Needed by RandomPlayer
std::vector<bgf::Move<char>> FourBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    int dx[4] = { -1, 1, 0, 0 };
    int dy[4] = { 0, 0, -1, 1 };

    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            if (board[i][j] != symbol) continue;
            for (int d = 0; d < 4; ++d) {
                int nx = i + dx[d];
                int ny = j + dy[d];
                if (in_bounds(nx, ny) && board[nx][ny] == BLANK) {
                    moves.emplace_back(nx, ny, symbol, i, j);
                }
            }
        }
    }
    return moves;
}

// ==================== FourUI ====================

FourUI::FourUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FourUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::HUMAN)
            return std::make_shared<bgf::Player<char>>(name, symbol, type);

        // Random, and "Smart AI" falls back to Random (no minimax for this game)
        return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> FourUI::get_human_move(const bgf::Player<char>& player) {
    int fx, fy, tx, ty;
    std::cout << player.get_name() << " (" << player.get_symbol()
        << "), enter from_x from_y to_x to_y: ";

    while (!(std::cin >> fx >> fy >> tx >> ty)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter 4 numbers: ";
    }

    return bgf::Move<char>(tx, ty, player.get_symbol(), fx, fy);
}
