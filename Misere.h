//
// Created by Adham on 12/7/2026.
//

#ifndef ASSIGN_3_MISÈRE_H
#define ASSIGN_3_MISÈRE_H


#include "BoardGame_Framework.h" // Your bgf header
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>


class MisereBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';

public:
    MisereBoard();

    bool update_board(const bgf::Move<char>& move) override;

    bool is_win(const bgf::Player<char>& player) const override;

    bool is_lose(const bgf::Player<char>& player) const override;

    bool is_draw(const bgf::Player<char>& player) const override;

    bool undo_move(const bgf::Move<char>& move) override; // for AI

    std::unique_ptr<bgf::Board<char>> clone() const override; //for AI

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override; //for both AI and Computer
};

class MisereMinimaxPlayer : public bgf::Player<char> {
private:
    char opponent_symbol() const;
    int minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const;

public:
    MisereMinimaxPlayer(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};

class MisereConsoleUI : public bgf::ConsoleUI<char> {
public:
    MisereConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};


#endif // ASSIGN_3_MISÈRE_H
