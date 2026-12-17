//  ============================================================================
//  Program: Board Games Suite (Unified Menu)
//  Course : CS213 Object Oriented Programming (Year 2026-2027)
//  Faculty: Faculty of Computing and Artificial Intelligence, Cairo University
//  Instructor: Dr. Mohammad El-Ramly
//  Assignment 3
//            =========================================================
//                              Team Members
//  ----------------------------------------------------------------------------
//       1. Name : [Ali Sayed Khamis El-Sayed] | ID : [20250399] | Section : [Lab 6] |
//       Games   : 1 (SUS), 2 (Four-in-a-row)
//
//       2. Name : [Mohamed Salah Mohamed Ashour] | ID : [20250569] | Section : [Lab 6] |
//       Games   : 3 (5x5 Tic-Tac-Toe), 4 (Word Tic-Tac-Toe)
//
//       3. Name : [Adham Ahmed Mahfouz Mostafa] | ID : [20251038] | Section : [Lab 6] |
//       Games   : 5 (Misere Tic-Tac-Toe), 6 (Diamond Tic-Tac-Toe)
//
//       4. Name : [Abdullah Medhat Zakaria Hassan] | ID : [20251248] | Section : [Lab 6] |
//       Games   : 7 (4x4 Tic-Tac-Toe), 8 (Pyramid Tic-Tac-Toe)
//
//       Group Games : [ write the 3 games you chose from 9 - 13 ]
//
//       Repository link : https://github.com/abdalahmedhat31-art/oop-board-games
//       Video link      : [ YouTube link ]
//  ----------------------------------------------------------------------------
//            =========================================================
//
//  HOW TO USE THIS FILE
//  --------------------
//  1. Every game has ONE function in the "Games section" below.
//     Right now each function is an empty placeholder.
//  2. Each teammate takes his game's old main code (the part that builds the
//     board / UI / players and runs the GameEngine) and pastes it inside his
//     function body, at the place marked  >>> PASTE YOUR GAME CODE HERE <<<
//  3. Each teammate adds his own #include lines (his game .h files) in the
//     "Games includes" block just below.
//  4. Do NOT touch BoardGame_Framework.h.
//  ============================================================================


// ---------------------------------------------------------------------------
//  Games includes  (each teammate adds his headers here)
// ---------------------------------------------------------------------------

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
        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}