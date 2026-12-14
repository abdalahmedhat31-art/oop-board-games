#include "SUS_Game.h"
#include <algorithm>

SUSBoard::SUSBoard() : bgf::Board<char>(3, 3, '.') {}

bool SUSBoard::is_sequence(char a, char b, char c, char first, char middle) const {
    return (a == first && b == middle && c == first);
}

int SUSBoard::count_sequences(char player_symbol) const {
    int count = 0;
    char first = player_symbol;
    char middle = (player_symbol == 'S') ? 'U' : 'S';

    for (int i = 0; i < 3; i++) {
        if (is_sequence(board[i][0], board[i][1], board[i][2], first, middle)) count++;
    }
    
    for (int j = 0; j < 3; j++) {
        if (is_sequence(board[0][j], board[1][j], board[2][j], first, middle)) count++;
    }

    if (is_sequence(board[0][0], board[1][1], board[2][2], first, middle)) count++;
    if (is_sequence(board[0][2], board[1][1], board[2][0], first, middle)) count++;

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
    n_moves++;
    return true;
}

bool SUSBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    if (board[x][y] == '.') return false;
    
    board[x][y] = '.';
    n_moves--;
    return true;
}

bool SUSBoard::is_win(const bgf::Player<char>& player) const {
    if (n_moves < 9) return false;

    int p1_score = count_sequences('S');
    int p2_score = count_sequences('U');

    if (player.get_symbol() == 'S') {
        return p1_score > p2_score;
    } else {
        return p2_score > p1_score;
    }
}

bool SUSBoard::is_draw(const bgf::Player<char>& player) const {
    if (n_moves < 9) return false;
    
    int p1_score = count_sequences('S');
    int p2_score = count_sequences('U');
    
    return p1_score == p2_score;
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

    int best_score = -1000;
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
    bgf::Player<char> ai_player("AI", symbol, bgf::PlayerType::AI);
    bgf::Player<char> human_player("Human", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_win(ai_player)) return 10 - depth;
    if (sim_board.is_win(human_player)) return depth - 10;
    if (sim_board.is_draw(ai_player)) return 0;

    if (is_maximizing) {
        int max_eval = -1000;
        auto moves = sim_board.get_valid_moves(symbol);
        
        for (const auto& move : moves) {
            sim_board.update_board(move);
            int eval = minimax(sim_board, depth + 1, false);
            sim_board.undo_move(move);
            max_eval = std::max(max_eval, eval);
        }
        return max_eval;
    } 
    else {
        int min_eval = 1000;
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
