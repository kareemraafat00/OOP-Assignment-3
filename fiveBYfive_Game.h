/**5 x 5 Tic Tac Toe
 Introduction: A variant played on a larger 5x5 grid where the goal is to have the most three-in-a-rowsequences.

 Board: A 5x5 grid.  Rules: Players take turns placing their mark in an empty square until only one square remainsempty.
This results in a total of 24 moves (12 for each player). */

#pragma once


#include "BoardGame_Framework.h" 
#include <memory>
#include <optional>
#include <vector>
using namespace std;


class fiveBYfiveBoard : public bgf::Board<char>
{
private:
    static constexpr char BLANK = ' ';
    
public:
    fiveBYfiveBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;

    // Count all horizontal, vertical, and diagonal 3-in-a-row lines
    int count_three_in_a_row(char sym) const;
    
    vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};


class fiveBYfiveUI : public bgf::ConsoleUI<char>
{
public:
    fiveBYfiveUI();

    array<shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;

};