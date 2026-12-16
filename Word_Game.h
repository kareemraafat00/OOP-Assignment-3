#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <random>
#include <string>
#include <unordered_set>
#include <vector>

using namespace std;

class WordBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    unordered_set<string> dictionary; 

public:
    WordBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    unique_ptr<bgf::Board<char>> clone() const override;
    vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class WordMinimaxPlayer : public bgf::Player<char> {
private:
    static constexpr int MAX_DEPTH = 2;  // how many moves ahead the AI looks
    mt19937 rng{ random_device{}() };

    int minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const;

public:
    WordMinimaxPlayer(string name, char symbol);

    optional<bgf::Move<char>> choose_move() override;
};

class WordUI : public bgf::ConsoleUI<char> {
public:
    WordUI();

    array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
