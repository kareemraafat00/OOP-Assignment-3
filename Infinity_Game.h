
#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

// Handles the board and the main rules of Infinity Tic-Tac-Toe.
class InfinityBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';

    // Stores the details of a previous move.
    struct OldMove {
        int x;
        int y;
        char symbol;
    };

    // Keeps moves in the order they were played.
    std::vector<OldMove> moveHistory;

    // Stores removed moves so they can be restored when undoing.
    std::vector<std::optional<OldMove>> removedHistory;

public:
    InfinityBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;

    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    // Used by the AI to test moves without changing the actual board.
    std::unique_ptr<bgf::Board<char>> clone() const override;

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

// A computer player that tries to win or block before choosing randomly.
class InfinityAIPlayer : public bgf::Player<char> {
private:
    char opponent_symbol() const;

public:
    InfinityAIPlayer(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};

// Handles player setup and human input.
class InfinityConsoleUI : public bgf::ConsoleUI<char> {
public:
    InfinityConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
