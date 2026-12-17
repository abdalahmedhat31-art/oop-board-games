#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>

class NumericalTicTacToeUI : public bgf::ConsoleUI<int> // use [int] as the symbol type for Numerical Tic-Tac-Toe
{
public:
    NumericalTicTacToeUI();

    std::array<std::shared_ptr<bgf::Player<int>>, 2>
        setup_players() override;

    std::optional<bgf::Move<int>> //function to get a move from a human player
        get_human_move(const bgf::Player<int>& player) override; // to get a move from a human player, we need to know which player is making the move, so we pass in a reference to the player object
};