#pragma once
#include "BoardGame_Framework.h"
#include <vector>
#include <memory>
#include <string>

class FourInARowBoard : public bgf::Board<char> {
private:
    int get_lowest_empty_row(int col) const;
    int evaluate_window(char a, char b, char c, char d, char symbol) const;

public:
    FourInARowBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class FourInARowMinimaxPlayer : public bgf::Player<char> {
private:
    char opponent_symbol() const;
    int evaluate_board(bgf::Board<char>& sim_board) const;
    int minimax(bgf::Board<char>& sim_board, int depth, int max_depth, bool is_maximizing) const;

public:
    FourInARowMinimaxPlayer(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};
