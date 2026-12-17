#include <iostream>
#include "BoardGame_Framework.h"
#include "Memory.h"
#include "Misere.h"
#include "Infinity.h"
#include "Diamond.h"
#include "Four_Game.h"
#include "Pyramid_Game.h"
#include "Four_in_a_row.h"
#include "SUS.h"
#include "Word_Game.h"
#include "Five_By_Five_Game.h"
#include "Numerical.h"


void play_Memory_Tic_Tac_Toe() {
    auto ui = std::make_shared<MemoryConsoleUI>();
    auto board = std::make_shared<MemoryBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_Misere()
{
    auto ui = std::make_shared<MisereConsoleUI>();
    auto board = std::make_shared<MisereBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_Infinity()
{
    auto ui = std::make_shared<InfinityConsoleUI>();
    auto board = std::make_shared<InfinityBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_Diamond()
{
    auto ui = std::make_shared<DiamondConsoleUI>();
    auto board = std::make_shared<DiamondBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_four() {
    auto ui = std::make_shared<FourUI>();
    auto board = std::make_shared<FourBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_pyramid() {
    auto ui = std::make_shared<PyramidUI>();
    auto board = std::make_shared<PyramidBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_four_in_a_row() {
    auto ui = std::make_shared<FourInARowConsoleUI>();
    auto board = std::make_shared<FourInARowBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game{board, players, ui};
    game.run();
}

void play_sus() {
    auto ui = std::make_shared<SUSConsoleUI>();
    auto board = std::make_shared<SUSBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game{board, players, ui};
    game.run();
}

void play_Word() {
    auto ui = std::make_shared<WordConsoleUI>();
    auto board = std::make_shared<WordBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game{board, players, ui};
    game.run();
}

void play_FiveByFive() {
    auto ui = std::make_shared<FiveByFiveConsoleUI>();
    auto board = std::make_shared<FiveByFiveBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game{board, players, ui};
    game.run();
}

void play_numerical() {
    auto ui = std::make_shared<NumericalConsoleUI>();
    auto board = std::make_shared<NumericalBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<int> game{board, players, ui};
    game.run();
}

int main() {
    while (true) {
        std::cout << "\n==============================\n"
            << "   FCAI Board Games Menu\n"
            << "==============================\n"
            << "1. Memory Tic-Tac-Toe\n"
            << "2. Misere Tic-Tac-Toe\n"
            << "3. Infinity Tic-Tac-Toe\n"
            << "4. Diamond Tic-Tac-Toe\n"
            << "5. 4 x 4 Tic-Tac-Toe\n"
            << "6. Pyramid Tic-Tac-Toe\n"
            << "7. Four-in-a-Row\n"
            << "8. SUS\n"
            << "9. Word\n"
            << "10.Five-By-Five\n"
            << "11.Numerical\n"
            << "0. Exit\n"
            << "Choose a game: ";

        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0)
            break;

        switch (choice)
        {
        case 1:
            play_Memory_Tic_Tac_Toe();
            break;
        case 2:
            play_Misere();
            break;
        case 3:
            play_Infinity();
            break;
        case 4:
            play_Diamond();
            break;
        case 5:
            play_four();
            break;
        case 6:
            play_pyramid();
            break;
        case 7:
            play_four_in_a_row();
            break;
        case 8:
            play_sus();
            break;
        case 9:
            play_Word();
            break;
        case 10:
            play_FiveByFive();
            break;
        case 11:
            play_numerical();
            break;
        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}
