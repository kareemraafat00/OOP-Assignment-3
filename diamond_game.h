#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <vector>

class DiamondBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';    
    static constexpr char OUTSIDE = '#';  // cell outside the diamond (cannot be used)
    static constexpr int SIZE = 7;        // the grid is 7x7
    static constexpr int TOTAL_CELLS = 25; // number of playable cells

    // checks how many consecutive symbols of the same type are in a certain direction
    int longest_line(char s, int dx, int dy) const;

public:
    DiamondBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class DiamondUI : public bgf::ConsoleUI<char> {
public:
    DiamondUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
