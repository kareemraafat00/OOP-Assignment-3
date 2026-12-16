#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

// SUS: Player 1 always places 'S', Player 2 always places 'U'.
// Every move scores one point for each "S-U-S" it completes.
// The game ends when the board is full; the higher score wins.
class SUSBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    int score_s = 0;                 // points of the player using 'S'
    int score_u = 0;                 // points of the player using 'U'
    std::vector<int> gained;         // points gained by each move (needed for undo)

    int count_sus_through(int x, int y) const;   // SUS lines that pass through (x,y)
    bool is_full() const { return n_moves == rows * columns; }

public:
    SUSBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    int get_score(char symbol) const { return symbol == 'S' ? score_s : score_u; }
};

class SUSConsoleUI : public bgf::ConsoleUI<char> {
private:
    std::shared_ptr<const SUSBoard> board;   // only used to print the scores

public:
    explicit SUSConsoleUI(std::shared_ptr<const SUSBoard> b);

    void display_board_matrix(const std::vector<std::vector<char>>& matrix) const override;
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

// Smart AI for SUS: Minimax over the whole game (only 9 cells).
// Score of a finished game = my points - opponent points.
class SUSMinimaxPlayer : public bgf::Player<char> {
private:
    char opponent_symbol() const;
    int minimax(SUSBoard& sim, bool is_maximizing) const;

public:
    SUSMinimaxPlayer(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};
