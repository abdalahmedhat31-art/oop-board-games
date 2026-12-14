#pragma once
#include "BoardGame_Framework.h"
#include "SUS_Game.h"

class SUSConsoleUI : public bgf::ConsoleUI<char> {
public:
    SUSConsoleUI() : bgf::ConsoleUI<char>(3) {}
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
};
