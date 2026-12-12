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

#include <iostream>
#include <string>
#include <vector>

// ---------------------------------------------------------------------------
//  Games includes  (each teammate adds his headers here)
// ---------------------------------------------------------------------------
// #include "BoardGame_Framework.h"
// #include "SUS_Game.h"
// #include "FourInARow_Game.h"
// #include "FiveByFive_Game.h"
// #include "Word_Game.h"
// #include "Misere_Game.h"
// #include "Diamond_Game.h"
// #include "FourByFour_Game.h"
// #include "Pyramid_Game.h"
// #include "Numerical_Game.h"
// #include "Obstacles_Game.h"
// #include "Infinity_Game.h"
// #include "Ultimate_Game.h"
// #include "Memory_Game.h"

using namespace std;

/*========================================================================================================
 *=======================================       Helper Functions
 *========================================================================================================
 */

// Type of a player, chosen from the menu and passed to every game
enum class PlayerKind
{
    HUMAN = 1,
    RANDOM = 2,
    SMART_AI = 3
};

// Lowercase function
string
lowerCase(string input)
{
    for (char& character : input)
    {
        character = (char)tolower(character);
    }
    return input;
}

// Exit program if the user typed "exit"
void
checkExit(const string& input)
{
    if (lowerCase(input) == "exit")
    {
        cout << "Exiting program...\n";
        exit(0);
    }
}

// Read a whole line safely
string
getSafeString()
{
    string input;
    getline(cin >> ws, input);
    checkExit(input);
    return input;
}

// Read an integer safely (keeps asking until the input is a valid number)
int
getSafeInt()
{
    while (true)
    {
        string input = getSafeString();
        try
        {
            return stoi(input);
        }
        catch (...)
        {
            cerr << "Invalid input. Please enter a number (int)\n";
        }
    }
}

// Ask the user to choose the type of one player
PlayerKind
choosePlayerKind(int playerNumber)
{
    while (true)
    {
        cout << "\nChoose the type of Player " << playerNumber << ":\n";
        cout << "1. Human\n";
        cout << "2. Random computer\n";
        cout << "3. Smart AI\n";
        cout << "Choice: ";
        const int choice = getSafeInt();

        if (choice >= 1 && choice <= 3)
        {
            return static_cast<PlayerKind>(choice);
        }
        cerr << "Invalid choice. Please enter 1, 2 or 3.\n";
    }
}

// Placeholder message used by games that are not pasted yet
void
notImplementedYet(const string& gameName)
{
    cout << "\n[" << gameName << "] is not added to the menu yet.\n";
}

/*========================================================================================================
 *=====================================       Games section
 *  Each function receives the type of the two players chosen from the menu.
 *  Paste the body of your game's old main() inside your function.
 *========================================================================================================
 */

// ---------------------------- Individual games -----------------------------

// Game 1: SUS   (Student 1)
void
playSUS(PlayerKind player1, PlayerKind player2)
{
    // >>> PASTE YOUR GAME CODE HERE <<<
    notImplementedYet("SUS");
}

// Game 2: Four-in-a-row   (Student 1)
void
playFourInARow(PlayerKind player1, PlayerKind player2)
{
    // >>> PASTE YOUR GAME CODE HERE <<<
    notImplementedYet("Four-in-a-row");
}

// Game 3: 5 x 5 Tic-Tac-Toe   (Student 2)
void
playFiveByFive(PlayerKind player1, PlayerKind player2)
{
    // >>> PASTE YOUR GAME CODE HERE <<<
    notImplementedYet("5 x 5 Tic-Tac-Toe");
}

// Game 4: Word Tic-Tac-Toe   (Student 2)
void
playWordTicTacToe(PlayerKind player1, PlayerKind player2)
{
    // >>> PASTE YOUR GAME CODE HERE <<<
    notImplementedYet("Word Tic-Tac-Toe");
}

// Game 5: Misere Tic-Tac-Toe   (Student 3)
void
playMisere(PlayerKind player1, PlayerKind player2)
{
    // >>> PASTE YOUR GAME CODE HERE <<<
    notImplementedYet("Misere Tic-Tac-Toe");
}

// Game 6: Diamond Tic-Tac-Toe   (Student 3)
void
playDiamond(PlayerKind player1, PlayerKind player2)
{
    // >>> PASTE YOUR GAME CODE HERE <<<
    notImplementedYet("Diamond Tic-Tac-Toe");
}

// Game 7: 4 x 4 Tic-Tac-Toe   (Student 4)
void
playFourByFour(PlayerKind player1, PlayerKind player2)
{
    // >>> PASTE YOUR GAME CODE HERE <<<
    notImplementedYet("4 x 4 Tic-Tac-Toe");
}

// Game 8: Pyramid Tic-Tac-Toe   (Student 4)
void
playPyramid(PlayerKind player1, PlayerKind player2)
{
    // >>> PASTE YOUR GAME CODE HERE <<<
    notImplementedYet("Pyramid Tic-Tac-Toe");
}

// ------------------------------- Group games -------------------------------
// Keep only the 3 games your team chose. Delete the other 2 functions and
// their lines in gamesList[] and in the switch inside main().

// Game 9: Numerical Tic-Tac-Toe
void
playNumerical(PlayerKind player1, PlayerKind player2)
{
    // >>> PASTE YOUR GAME CODE HERE <<<
    notImplementedYet("Numerical Tic-Tac-Toe");
}

// Game 10: Obstacles Tic-Tac-Toe
void
playObstacles(PlayerKind player1, PlayerKind player2)
{
    // >>> PASTE YOUR GAME CODE HERE <<<
    notImplementedYet("Obstacles Tic-Tac-Toe");
}

// Game 11: Infinity Tic-Tac-Toe
void
playInfinity(PlayerKind player1, PlayerKind player2)
{
    // >>> PASTE YOUR GAME CODE HERE <<<
    notImplementedYet("Infinity Tic-Tac-Toe");
}

// Game 12: Ultimate Tic-Tac-Toe
void
playUltimate(PlayerKind player1, PlayerKind player2)
{
    // >>> PASTE YOUR GAME CODE HERE <<<
    notImplementedYet("Ultimate Tic-Tac-Toe");
}

// Game 13: Memory Tic-Tac-Toe
void
playMemory(PlayerKind player1, PlayerKind player2)
{
    // >>> PASTE YOUR GAME CODE HERE <<<
    notImplementedYet("Memory Tic-Tac-Toe");
}

/*========================================================================================================
 *=====================================       Menu section
 *========================================================================================================
 */

// Games list: {name, number}. Remove the lines of the group games you did not choose.
const vector<pair<string, int>> gamesList = {
    {"SUS", 1},
    {"Four-in-a-row", 2},
    {"5 x 5 Tic-Tac-Toe", 3},
    {"Word Tic-Tac-Toe", 4},
    {"Misere Tic-Tac-Toe", 5},
    {"Diamond Tic-Tac-Toe", 6},
    {"4 x 4 Tic-Tac-Toe", 7},
    {"Pyramid Tic-Tac-Toe", 8},
    {"Numerical Tic-Tac-Toe", 9},
    {"Obstacles Tic-Tac-Toe", 10},
    {"Infinity Tic-Tac-Toe", 11},
    {"Ultimate Tic-Tac-Toe", 12},
    {"Memory Tic-Tac-Toe", 13},
};

void
displayMenu()
{
    cout << "\n================================\n";
    cout << "        Board Games Suite\n";
    cout << "================================\n";
    cout << "Please choose a game:\n";
    for (const auto& [gameName, number] : gamesList)
    {
        cout << number << ". " << gameName << "\n";
    }
    cout << "0. Exit\n";
    cout << "--------------------------------\n";
    cout << "(Type exit at any time to close the program)\n";
    cout << "Game choice: ";
}

/*========================================================================================================
 *=====================================       Main Function
 *========================================================================================================
 */
int
main()
{
    while (true)
    {
        displayMenu();
        const int game = getSafeInt();

        if (game == 0)
        {
            cout << "Exiting program...\n";
            break;
        }

        // Check the number is in the menu before asking about players
        bool exists = false;
        for (const auto& item : gamesList)
        {
            if (item.second == game)
            {
                exists = true;
            }
        }
        if (!exists)
        {
            cerr << "Invalid menu choice. Please select a number from the menu.\n";
            continue;
        }

        // Choose the type of the two players
        const PlayerKind player1 = choosePlayerKind(1);
        const PlayerKind player2 = choosePlayerKind(2);

        switch (game)
        {
        case 1:
            playSUS(player1, player2);
            break;

        case 2:
            playFourInARow(player1, player2);
            break;

        case 3:
            playFiveByFive(player1, player2);
            break;

        case 4:
            playWordTicTacToe(player1, player2);
            break;

        case 5:
            playMisere(player1, player2);
            break;

        case 6:
            playDiamond(player1, player2);
            break;

        case 7:
            playFourByFour(player1, player2);
            break;

        case 8:
            playPyramid(player1, player2);
            break;

        case 9:
            playNumerical(player1, player2);
            break;

        case 10:
            playObstacles(player1, player2);
            break;

        case 11:
            playInfinity(player1, player2);
            break;

        case 12:
            playUltimate(player1, player2);
            break;

        case 13:
            playMemory(player1, player2);
            break;

        default:
            cerr << "Invalid menu choice. Please select a number from the menu.\n";
            break;
        }
    }
    return 0;
}
