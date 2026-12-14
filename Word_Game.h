#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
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
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class WordUI : public bgf::ConsoleUI<char> {
public:
    WordUI();

    array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};