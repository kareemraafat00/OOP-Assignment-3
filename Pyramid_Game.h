#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

using namespace std;

// A pyramid board with one top cell, three middle cells, and five base cells.
// Represents the nine playable cells of the pyramid inside a 3x5 matrix.
class PyramidBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    static constexpr char OUTSIDE = '#';

    bool is_playable(int x, int y) const;

public:
    PyramidBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    unique_ptr<bgf::Board<char>> clone() const override;
    vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class PyramidMinimaxPlayer : public bgf::Player<char> {
private:
    static constexpr int MAX_DEPTH = 9;
    mt19937 rng{ random_device{}() };

    int minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const;

public:
    PyramidMinimaxPlayer(string name, char symbol);
    optional<bgf::Move<char>> choose_move() override;
};

class PyramidConsoleUI : public bgf::ConsoleUI<char> {
public:
    PyramidConsoleUI();

    array<shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
    void display_board_matrix(const vector<vector<char>>& matrix) const override;
};
