#include "Numerical_Tic_Tac_Toe_UI.h"
#include <iostream>
#include <limits>

using namespace std;
using namespace bgf;

NumericalTicTacToeUI::NumericalTicTacToeUI()
    :ConsoleUI<int>(3) // set cell width to 3 for better display of numbers
{
}

array<shared_ptr<Player<int>>, 2> 
NumericalTicTacToeUI::setup_players() // function to set up the players for the game
{
    string name1 = prompt_player_name(" MOHAMMAD ");
    string name2 = prompt_player_name(" ALI ");

    auto player1 = make_shared<bgf::Player<int>>(
        name1, 1, PlayerType::HUMAN
    );

    auto player2 = make_shared<Player<int>>( // create a shared pointer to a Player object for player 2
        name2, 2, PlayerType::HUMAN
    );

    return { player1, player2 }; // return an array of shared pointers to the two players
}

optional<Move<int>>
NumericalTicTacToeUI::get_human_move(
    const Player<int>& player)
{
    int row, col, number;

    cout << "\n" << player.get_name();

    if (player.get_symbol() == 1)
        cout << " (Odd Player)";
    else
        cout << " (Even Player)";

    cout << "\nEnter row, column and number: ";

    while (!(cin >> row >> col >> number))
    {
        cin.clear();
        cin.ignore(
            numeric_limits<streamsize>::max(), '\n'
        );

        cout << "Invalid input. Enter row, column and number: ";
    }

    // TODO:
    // 1. Check that row and col are between 0 and 2.
    // 2. Check that number is between 1 and 9.
    // 3. Check that the number belongs to the current player.
    // 4. Return the move.

    return Move<int>(row, col, number);
}