#include "Five_By_Five_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>

// ==================== FiveByFiveBoard ====================

FiveByFiveBoard::FiveByFiveBoard()
    : bgf::Board<char>(5, 5, BLANK) {
}

bool FiveByFiveBoard::update_board(const bgf::Move<char>& move) { // changes are happeinng
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (n_moves >= 24 || !in_bounds(x, y) || board[x][y] != BLANK) { // Board is full or move is out of bounds or cell is not blank
        return false;
    }

    board[x][y] = sym; //
    ++n_moves;
    return true; // Move was successful if returned false, the board state remains unchanged
}

bool FiveByFiveBoard::undo_move(const bgf::Move<char>& move) { // use this when user wants to undo a move, or when AI is backtracking
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}
// use encapsulation here
// vertical , horizontal, diagonal Characters are checked for three in a row, if found return true
//to knowe how player have more number of three sequintal
int FiveByFiveBoard::count_three_in_a_row(char s) const { 
    int count = 0;

    // if any of "X" or "O" in three sequntal in 'row' 
    for (int i = 0; i < 5; ++i) {
        for (int j = 0; j <= 2; ++j) {
            if (board[i][j] == s && board[i][j + 1] == s && board[i][j + 2] == s)
                ++count;
        }
    }

    // if any of "X" or "O" in three sequntal in 'colum'
    for (int i = 0; i <= 2; ++i) {
        for (int j = 0; j < 5; ++j) {
            if (board[i][j] == s && board[i + 1][j] == s && board[i + 2][j] == s)
                ++count;
        }
    }

    // if any of "X" or "O" in three sequntal in 'diagonal skew right'
    for (int i = 0; i <= 2; ++i) {
        for (int j = 0; j <= 2; ++j) {
            if (board[i][j] == s && board[i + 1][j + 1] == s && board[i + 2][j + 2] == s)
                ++count;
        }
    }

    // if any of "X" or "O" in three sequntal in 'diagonal skew left'
    for (int i = 0; i <= 2; ++i) {
        for (int j = 2; j < 5; ++j) {
            if (board[i][j] == s && board[i + 1][j - 1] == s && board[i + 2][j - 2] == s)
                ++count;
        }
    }

    return count;
}

//  
bool FiveByFiveBoard::is_win(const bgf::Player<char>& player) const {
    if (n_moves < 24) return false;
    char s = player.get_symbol(); // symbol of player
    char opp = (s == 'X') ? 'O' : 'X'; // symbol of oppsite player
    return count_three_in_a_row(s) > count_three_in_a_row(opp); // if count of s > opp ,then you win 
}

bool FiveByFiveBoard::is_lose(const bgf::Player<char>& player) const {
    if (n_moves < 24) return false;
    char s = player.get_symbol();
    char opp = (s == 'X') ? 'O' : 'X';
    return count_three_in_a_row(s) < count_three_in_a_row(opp); // if count of s < opp  ,then you lose
}

bool FiveByFiveBoard::is_draw(const bgf::Player<char>& player) const {
    if (n_moves < 24) return false;
    char s = player.get_symbol();
    char opp = (s == 'X') ? 'O' : 'X';
    return count_three_in_a_row(s) == count_three_in_a_row(opp); // s = opp , then equal
}

std::unique_ptr<bgf::Board<char>> FiveByFiveBoard::clone() const {
    return std::make_unique<FiveByFiveBoard>(*this);
}

// do list of valid moves, if board is full return empty vector
std::vector<bgf::Move<char>> FiveByFiveBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    if (n_moves >= 24) return moves;

    moves.reserve(25 - n_moves); // 
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);  // do  
            }
        }
    }
    return moves;
}

FiveByFiveConsoleUI::FiveByFiveConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

// use this function to setup players, and return array of two players
// use polymorphism
std::array<std::shared_ptr<bgf::Player<char>>, 2> FiveByFiveConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> { // label is player X or player O, symbol is 'X' or 'O'
        std::string name = prompt_player_name(label); // this function print :: enter Player name : 
        bgf::PlayerType type = prompt_player_type(label); // this function print :: human or ai or random

        // creat a 
        switch (type) {
        case bgf::PlayerType::RANDOM:
        case bgf::PlayerType::AI: // 
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN); // 
        }
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}



std::optional<bgf::Move<char>> FiveByFiveConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), enter x and y (0 to 4): ";

    // validate input to ensure x and y are within the bounds of the board (0 to 4)          
    while (!(std::cin >> x >> y) || x < 0 || x > 4 || y < 0 || y > 4) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 4: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
