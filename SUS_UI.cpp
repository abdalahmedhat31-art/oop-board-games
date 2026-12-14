#include "SUS_UI.h"
#include <iostream>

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
    
    int choice;
    std::cin >> choice;

    if (choice == 2) {
        players[1] = std::make_shared<SUSMinimaxPlayer>("Smart AI", 'U');
    } 
    else if (choice == 3) {
        players[1] = std::make_shared<bgf::RandomPlayer<char>>("Random Bot", 'U');
    } 
    else {
        players[1] = std::make_shared<bgf::Player<char>>("Player 2", 'U', bgf::PlayerType::HUMAN);
    }

    std::cout << "\nGame starting!\n\n";
    return players;
}
