/**Introduction: A mathematical variant where players use numbers with the objective of makingalinesumto 15. 
 *  Board: A 3x3 grid. 
 *  Rules: Player 1 uses odd numbers (1, 3, 5, 7, 9) and Player 2 uses even numbers (2, 4, 6, 8). 
 * Players alternate placing one number in an empty cell, and each number can only be used once. 
 *  Winning Condition: A player wins by placing three numbers in a row, column, or diagonal that adduptoexactly 15. 
 * If all cells are filled and no line sums to 15, the game is a draw. */
#pragma once
 
#include "BoardGame_Framework.h" // Your bgf header
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>
using namespace std;

// Board class for Numerical Tic-Tac-Toe (3x3 grid, target line sum = 15)
class NumBoard : public bgf::Board<int> {
private:
    static constexpr int BLANK = 0; // Value representing an empty cell
    bool used[10]{};                // Tracks which numbers (1..9) have already been played

public:
    NumBoard();

    // Validates and places a number on the board
    bool update_board(const bgf::Move<int>& move) override;

    // Checks if any row, column, or diagonal sums to 15
    bool is_win(const bgf::Player<int>& player) const override;

    // Checks if all 9 cells are filled with no winning line
    bool is_draw(const bgf::Player<int>& player) const override;

    // Returns all valid moves (empty cells + unused numbers for the current player)
    vector<bgf::Move<int>> get_valid_moves(int symbol) const override;
};

// Console UI class for player setup and reading moves in Numerical Tic-Tac-Toe
class NumUI : public bgf::ConsoleUI<int> {
public:
    NumUI();

    // Creates Player 1 (odd numbers) and Player 2 (even numbers)
    array<std::shared_ptr<bgf::Player<int>>, 2> setup_players() override;

    // Prompts a human player for (x, y) coordinates and a chosen number
    optional<bgf::Move<int>> get_human_move(const bgf::Player<int>& player) override;
};
