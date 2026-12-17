#include "Numerical.h"
#include <iostream>
#include <limits>

// ---------------------- NumericalBoard ----------------------

NumericalBoard::NumericalBoard() : bgf::Board<int>{3, 3, 0} {}

bool NumericalBoard::is_line_sum_15(int a, int b, int c) const {
    return a != 0 && b != 0 && c != 0 && (a + b + c == 15);
}

bool NumericalBoard::is_number_used(int number) const {
    return used_numbers_.count(number) > 0;
}

bool NumericalBoard::update_board(const bgf::Move<int>& move) {
    int r = move.get_x();
    int c = move.get_y();
    int num = move.get_symbol();

    if (!in_bounds(r, c) || board[r][c] != 0) return false;
    if (num < 1 || num > 9) return false;
    if (is_number_used(num)) return false;

    // Even moves (0, 2, 4, 6, 8) -> Odd player (1, 3, 5, 7, 9)
    // Odd moves  (1, 3, 5, 7)    -> Even player (2, 4, 6, 8)
    bool expect_odd = (n_moves % 2 == 0);
    if (expect_odd && (num % 2 == 0)) return false;
    if (!expect_odd && (num % 2 != 0)) return false;

    board[r][c] = num;
    used_numbers_.insert(num);
    n_moves++;
    return true;
}

bool NumericalBoard::undo_move(const bgf::Move<int>& move) {
    int r = move.get_x();
    int c = move.get_y();

    if (!in_bounds(r, c) || board[r][c] == 0) return false;

    used_numbers_.erase(board[r][c]);
    board[r][c] = 0;
    n_moves--;
    return true;
}

bool NumericalBoard::is_win(const bgf::Player<int>& player) const {
    (void)player;
    for (int i = 0; i < 3; i++) {
        if (is_line_sum_15(board[i][0], board[i][1], board[i][2])) return true;
        if (is_line_sum_15(board[0][i], board[1][i], board[2][i])) return true;
    }
    if (is_line_sum_15(board[0][0], board[1][1], board[2][2])) return true;
    if (is_line_sum_15(board[0][2], board[1][1], board[2][0])) return true;

    return false;
}

bool NumericalBoard::is_draw(const bgf::Player<int>& player) const {
    return n_moves == 9 && !is_win(player);
}

std::unique_ptr<bgf::Board<int>> NumericalBoard::clone() const {
    return std::make_unique<NumericalBoard>(*this);
}

std::vector<bgf::Move<int>> NumericalBoard::get_valid_moves(int symbol) const {
    std::vector<bgf::Move<int>> moves;
    bool use_odd = (symbol == 1);

    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            if (board[r][c] != 0) continue;
            for (int num = (use_odd ? 1 : 2); num <= 9; num += 2) {
                if (!is_number_used(num)) {
                    moves.emplace_back(r, c, num);
                }
            }
        }
    }
    return moves;
}

// ---------------------- NumericalConsoleUI ----------------------

NumericalConsoleUI::NumericalConsoleUI() : bgf::ConsoleUI<int>{3} {}

std::array<std::shared_ptr<bgf::Player<int>>, 2> NumericalConsoleUI::setup_players() {
    std::cout << "\n=== WELCOME TO NUMERICAL TIC-TAC-TOE ===\n";
    std::string name1 = prompt_player_name("Player 1 (Odd: 1,3,5,7,9)");
    bgf::PlayerType type1 = prompt_player_type(name1);

    std::string name2 = prompt_player_name("Player 2 (Even: 2,4,6,8)");
    bgf::PlayerType type2 = prompt_player_type(name2);

    std::shared_ptr<bgf::Player<int>> p1;
    if (type1 == bgf::PlayerType::RANDOM) {
        p1 = std::make_shared<bgf::RandomPlayer<int>>(name1, 1);
    } else {
        p1 = std::make_shared<bgf::Player<int>>(name1, 1, bgf::PlayerType::HUMAN);
    }

    std::shared_ptr<bgf::Player<int>> p2;
    if (type2 == bgf::PlayerType::RANDOM) {
        p2 = std::make_shared<bgf::RandomPlayer<int>>(name2, 2);
    } else {
        p2 = std::make_shared<bgf::Player<int>>(name2, 2, bgf::PlayerType::HUMAN);
    }

    return {p1, p2};
}

std::optional<bgf::Move<int>> NumericalConsoleUI::get_human_move(const bgf::Player<int>& player) {
    int row {};
    int col {};
    int number {};

    bool is_odd_player = (player.get_symbol() == 1);

    while (true) {
        std::cout << "\n" << player.get_name()
                  << (is_odd_player ? " (Odd: 1,3,5,7,9)" : " (Even: 2,4,6,8)")
                  << "\nEnter row (0-2), column (0-2), and number: ";

        if (!(std::cin >> row >> col >> number)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter three integers.\n";
            continue;
        }

        if (row < 0 || row > 2 || col < 0 || col > 2) {
            std::cout << "Row and column must be between 0 and 2.\n";
            continue;
        }

        if (number < 1 || number > 9) {
            std::cout << "Number must be between 1 and 9.\n";
            continue;
        }

        if (is_odd_player && (number % 2 == 0)) {
            std::cout << "You must choose an ODD number (1, 3, 5, 7, 9).\n";
            continue;
        }

        if (!is_odd_player && (number % 2 != 0)) {
            std::cout << "You must choose an EVEN number (2, 4, 6, 8).\n";
            continue;
        }

        return bgf::Move<int>{row, col, number};
    }
}