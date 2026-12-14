#include "Word_Game.h"
#include <cctype>
#include <fstream>
#include <iostream>
#include <limits>

void WordBoard::load_dictionary(const std::string& filename) {
    std::ifstream file(filename); // to read the file, if file is not found, return
    if (!file.is_open()) return; // If the file cannot be opened, return without loading any words

    std::string word;
    while (file >> word) {
        for (char& c : word) {
            c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
        }
        if (word.size() == 3) {
            dictionary.insert(word);
        }
    }
}

WordBoard::WordBoard()
    : bgf::Board<char>(3, 3, BLANK) {
    load_dictionary("dic.txt"); // to load the dictionary from the file "dic.txt" when the board is initialized to memory
}

bool WordBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = static_cast<char>(std::toupper(static_cast<unsigned char>(move.get_symbol())));

    if (!in_bounds(x, y) || board[x][y] != BLANK || !std::isalpha(static_cast<unsigned char>(sym))) { // isalpha checks if the character is a letter A to Z, if not return false
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool WordBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool WordBoard::is_valid_word(char a, char b, char c) const {
    if (a == BLANK || b == BLANK || c == BLANK) {
        return false;
    }
    std::string w{ a, b, c };
    return dictionary.count(w) > 0; // standard library function count() returns the number of elements in the set that match the given value. If the word is found in the dictionary, it returns a count greater than 0, indicating that the word is valid. Otherwise, it returns 0, indicating that the word is not valid.
}

bool WordBoard::is_win(const bgf::Player<char>& /*player*/) const {
    for (int i = 0; i < 3; ++i) {
        if (is_valid_word(board[i][0], board[i][1], board[i][2]) || // look for valid words in rows
            is_valid_word(board[0][i], board[1][i], board[2][i])) {
            return true;
        }
    }
    return is_valid_word(board[0][0], board[1][1], board[2][2]) ||
           is_valid_word(board[0][2], board[1][1], board[2][0]);
}

bool WordBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player); // case when all cells are filled and no valid word is formed, it is a draw
}

std::unique_ptr<bgf::Board<char>> WordBoard::clone() const {
    return std::make_unique<WordBoard>(*this);
}

std::vector<bgf::Move<char>> WordBoard::get_valid_moves(char /*symbol*/) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve((9 - n_moves) * 26); // Reserve space for the maximum possible moves (9 empty cells * 26 letters)

    // Loop through the board to find empty cells and generate moves for each letter A-Z
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                for (char c = 'A'; c <= 'Z'; ++c) {
                    moves.emplace_back(i, j, c);
                }
            }
        }
    }
    return moves;
}

WordConsoleUI::WordConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> WordConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
        case bgf::PlayerType::AI:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player 1", '1'),
        create_player("Player 2", '2')
    };
}

std::optional<bgf::Move<char>> WordConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    char letter;
    std::cout << "\n" << player.get_name()
              << ", enter x, y (0 to 2) and a letter (A-Z): ";

    while (!(std::cin >> x >> y >> letter) || x < 0 || x > 2 || y < 0 || y > 2 ||
           !std::isalpha(static_cast<unsigned char>(letter))) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter x (0-2), y (0-2), and a letter (A-Z): ";
    }

    letter = static_cast<char>(std::toupper(static_cast<unsigned char>(letter)));
    return bgf::Move<char>(x, y, letter);
}