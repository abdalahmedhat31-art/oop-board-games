/*#include "Five_By_Five_Game.h"
#include "BoardGame_Framework.h"
#include <algorithm>
#include <iostream>
#include <memory>


int main() {

auto board = std::make_shared<FiveByFiveBoard>();
auto ui = std::make_shared<FiveByFiveConsoleUI>();
auto players = ui->setup_players();
bgf::GameEngine<char> engine(board, players, ui);
engine.run();

return 0;
}
*/


#include "BoardGame_Framework.h"
#include "Word_Game.h"
#include <iostream>
#include <memory>

int main() {
    auto board = std::make_shared<WordBoard>();
    auto ui = std::make_shared<WordConsoleUI>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();

    return 0;
}

