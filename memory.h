
#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <optional>

using namespace std;

class MemoryBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    static constexpr char HIDDEN = '?'; 
    bool finished = false;              // true when the game ended 

    // A check method
    bool has_three(char s) const;

public:
    MemoryBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    // hide board from the players but the real symbols are still there for the game logic
    vector<std::vector<char>> get_display_matrix() const override;
};

class MemoryUI : public bgf::ConsoleUI<char> {
public:
    MemoryUI();

    array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
