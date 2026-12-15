#include "FourInARow_UI.h"
#include <iostream>
#include <limits>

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
