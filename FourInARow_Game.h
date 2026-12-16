#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

// Four-in-a-row (Connect Four style): 6 rows x 7 columns, pieces fall to the lowest free cell.
// The player only chooses a COLUMN; the board works out the row (gravity).
class FourInARowBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    static constexpr int WIN_LENGTH = 4;

    int landing_row(int col) const;   // lowest free row in column, or -1 if the column is full

public:
    FourInARowBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class FourInARowConsoleUI : public bgf::ConsoleUI<char> {
public:
    FourInARowConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

// Smart AI for Four-in-a-row: Minimax that looks a few moves ahead (SEARCH_DEPTH).
// It takes immediate wins, blocks the opponent's wins, and avoids moves that lose soon.
class FourInARowMinimaxPlayer : public bgf::Player<char> {
private:
    static constexpr int SEARCH_DEPTH = 5;

    char opponent_symbol() const;
    int minimax(bgf::Board<char>& sim, int depth, bool is_maximizing) const;

public:
    FourInARowMinimaxPlayer(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};
