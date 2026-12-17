#include "Diamond.h"
#include <algorithm>
#include <iostream>
#include <limits>

// ==================== XOBoard ====================

DiamondBoard::DiamondBoard() : bgf::Board<char>(7, 7, BLANK) {}

bool DiamondBoard::update_board(const bgf::Move<char>& move) {
  int x = move.get_x();
  int y = move.get_y();
  char sym = move.get_symbol();

  if (!in_bounds(x, y) || board[x][y] != BLANK) {
    return false;
  }

  board[x][y] = sym;
  ++n_moves;
  return true;
}

bool DiamondBoard::in_bounds(int x, int y) const {
  int mid = columns / 2;
  return 0 <= x && x < rows && std::abs(mid - x) <= y && y < columns - std::abs(mid - x);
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
  char s = player.get_symbol();

  int line{};
  bool has_three[4]{false};
  bool has_four[4]{false};

  int row_inc[4] = {0, 1, 1, 1};
  int col_inc[4] = {1, 0, 1, -1};

  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < columns; j++) {
      if (in_bounds(i, j) && board[i][j] == s) {
        for (int k = 0; k < 4; k++) {
          line = 0;
          int row = i;
          int col = j;
          if (in_bounds(row - row_inc[k], col - col_inc[k]) &&
              board[row - row_inc[k]][col - col_inc[k]] == s) {
            continue;
          }
          while (in_bounds(row, col) && board[row][col] == s) {
            line++;
            row += row_inc[k];
            col += col_inc[k];
          }
          if (line >= 4) {
            has_three[k] = true;
            has_four[k] = true;
          } else if (line >= 3) {
            has_three[k] = true;
          }
        }
      }
    }
  }

  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      if (has_four[i] && has_three[j] && i != j) {
        return true;
      }
    }
  }
  return false;
}

bool DiamondBoard::is_draw(const bgf::Player<char>& player) const {
  return n_moves == 25 && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> DiamondBoard::clone() const {
  return std::make_unique<DiamondBoard>(*this);
}

std::vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char symbol) const {
  std::vector<bgf::Move<char>> moves;
  moves.reserve(25 - n_moves);

  for (int i = 0; i < rows; ++i) {
    for (int j = 0; j < columns; ++j) {
      if (in_bounds(i, j) && board[i][j] == BLANK) {
        moves.emplace_back(i, j, symbol);
      }
    }
  }
  return moves;
}

// ==================== XOMinimaxPlayer ====================

DiamondMinimaxPlayer::DiamondMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {}

char DiamondMinimaxPlayer::opponent_symbol() const {
  return (this->symbol == 'X') ? 'O' : 'X';
}

int DiamondMinimaxPlayer::evaluate_player(const bgf::Board<char>& board, char sym) const {
    const auto& mat = board.get_board_matrix();
    int n = board.get_rows();
    int mid = n / 2;

    auto is_diamond_cell = [&](int r, int c) {
        return r >= 0 && r < n && c >= 0 && c < n &&
               (std::abs(mid - r) + std::abs(mid - c) <= mid);
    };

    int row_inc[4] = {0, 1, 1, 1};
    int col_inc[4] = {1, 0, 1, -1};

    int score = 0;
    int best_dir_threat[4] = {0, 0, 0, 0};

    for (int r = 0; r < n; ++r) {
        for (int c = 0; c < n; ++c) {
            if (!is_diamond_cell(r, c) || mat[r][c] != sym) continue;

            // Small bonus for controlling central cells (more line intersections)
            score += (mid - (std::abs(mid - r) + std::abs(mid - c))) * 2;

            for (int d = 0; d < 4; ++d) {
                int prev_r = r - row_inc[d];
                int prev_c = c - col_inc[d];
                if (is_diamond_cell(prev_r, prev_c) && mat[prev_r][prev_c] == sym) {
                    continue; // Already counted from the start of this streak
                }

                int len = 0;
                int cr = r, cc = c;
                while (is_diamond_cell(cr, cc) && mat[cr][cc] == sym) {
                    ++len;
                    cr += row_inc[d];
                    cc += col_inc[d];
                }

                // Check if either end of the streak is open (' ') to extend further
                int open_ends = 0;
                if (is_diamond_cell(prev_r, prev_c) && mat[prev_r][prev_c] == ' ') ++open_ends;
                if (is_diamond_cell(cr, cc) && mat[cr][cc] == ' ') ++open_ends;

                if (len >= 4) {
                    score += 120;
                    best_dir_threat[d] = std::max(best_dir_threat[d], 4);
                } else if (len == 3 && open_ends > 0) {
                    score += 40 * open_ends;
                    best_dir_threat[d] = std::max(best_dir_threat[d], 3);
                } else if (len == 2 && open_ends > 0) {
                    score += 10 * open_ends;
                    best_dir_threat[d] = std::max(best_dir_threat[d], 2);
                }
            }
        }
    }

    // Bonus for building threats in multiple distinct directions (required to win)
    int active_directions = 0;
    for (int d = 0; d < 4; ++d) {
        if (best_dir_threat[d] >= 2) ++active_directions;
    }
    if (active_directions >= 2) {
        score += active_directions * 25;
    }

    return score;
}

int DiamondMinimaxPlayer::evaluate_board(const bgf::Board<char>& board) const {
    return evaluate_player(board, this->symbol) -
           evaluate_player(board, opponent_symbol());
}

int DiamondMinimaxPlayer::minimax(bgf::Board<char>& sim_board, int depth, int max_depth,
                                  int alpha, int beta, bool is_maximizing) const {
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    // Terminal states use a large score (10000) so real wins/losses always outweigh heuristics
    if (sim_board.is_win(self_probe)) return 10000 - depth;
    if (sim_board.is_win(opp_probe)) return depth - 10000;
    if (sim_board.is_draw(self_probe)) return 0;

    // Depth cutoff: estimate the board position using our heuristic
    if (depth >= max_depth) {
        return evaluate_board(sim_board);
    }

    if (is_maximizing) {
        int best_score = std::numeric_limits<int>::min();
        for (const auto& move : sim_board.get_valid_moves(this->symbol)) {
            sim_board.update_board(move);
            int score = minimax(sim_board, depth + 1, max_depth, alpha, beta, false);
            sim_board.undo_move(move);

            best_score = std::max(best_score, score);
            alpha = std::max(alpha, best_score);
            if (beta <= alpha) break; // Alpha-beta cutoff
        }
        return best_score;
    } else {
        int best_score = std::numeric_limits<int>::max();
        for (const auto& move : sim_board.get_valid_moves(opponent_symbol())) {
            sim_board.update_board(move);
            int score = minimax(sim_board, depth + 1, max_depth, alpha, beta, true);
            sim_board.undo_move(move);

            best_score = std::min(best_score, score);
            beta = std::min(beta, best_score);
            if (beta <= alpha) break; // Alpha-beta cutoff
        }
        return best_score;
    }
}
std::optional<bgf::Move<char>> DiamondMinimaxPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim_board = board->clone();
    if (!sim_board) return std::nullopt;

    std::vector<bgf::Move<char>> candidates =
        sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;

    int max_depth = (candidates.size() <= 14) ? 5 : 4;
    int alpha = std::numeric_limits<int>::min();
    int beta = std::numeric_limits<int>::max();

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto& move : candidates) {
        sim_board->update_board(move);
        int score = minimax(*sim_board, 0, max_depth, alpha, beta, false);
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
        alpha = std::max(alpha, best_score);
    }

    return best_move;
}
// ==================== XOConsoleUI ====================

DiamondConsoleUI::DiamondConsoleUI() : bgf::ConsoleUI<char>(3) {}

void DiamondConsoleUI::display_board_matrix(const std::vector<std::vector<char>>& board) const {
  int n = 7;
  int mid = n / 2;

  std::cout << "     " << "0" << "   " << "1" << "   " << "2" << "   " << "3"<< "   " << "4" << "   " << "5" << "   " << "6\n";

  for (int i = 0; i < n; ++i) {
    int dist = std::abs(mid - i);
    int cells = n - 2 * dist;

    std::cout << std::string(dist * 4 + 3, ' ');

    std::cout << std::string(cells * 4 + 1, '-') << '\n';

    std::cout << i << std::string(dist * 4, ' ') << "  |";
    for (int j = dist; j < n - dist; ++j) {
      std::cout << " " << board[i][j] << " |";
    }
    std::cout << '\n';
  }

  std::cout << std::string(mid * 4 + 3, ' ') << "-----\n";
}

std::array<std::shared_ptr<bgf::Player<char>>, 2>DiamondConsoleUI::setup_players() {
  auto create_player = [this](
                           const std::string& label,
                           char symbol) -> std::shared_ptr<bgf::Player<char>> {
    std::string name = prompt_player_name(label);
    bgf::PlayerType type = prompt_player_type(label);

    switch (type) {
      case bgf::PlayerType::RANDOM:
        return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
      case bgf::PlayerType::AI:
        return std::make_shared<DiamondMinimaxPlayer>(name, symbol);
      case bgf::PlayerType::HUMAN:
      default:
        return std::make_shared<bgf::Player<char>>(name, symbol,
                                                   bgf::PlayerType::HUMAN);
    }
  };

  return {create_player("Player X", 'X'), create_player("Player O", 'O')};
}

std::optional<bgf::Move<char>> DiamondConsoleUI::get_human_move(const bgf::Player<char>& player) {
  int x, y;
  std::cout << "\n"
            << player.get_name() << " (" << player.get_symbol()
            << "), enter x and y (0 to 6): ";

  int mid = 3;

  while (!(std::cin >> x >> y) || !(0 <= x && x < 7 && std::abs(mid - x) <= y && y < 7 - std::abs(mid - x))) {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "Invalid input. Please enter two numbers between 0 and 6: ";
  }

  return bgf::Move<char>(x, y, player.get_symbol());
}