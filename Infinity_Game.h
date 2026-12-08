#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

using namespace std;

// Stores the board and the order of marks so the oldest one can be removed and restored.
class InfinityBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';

    struct OldMove {
        int x;
        int y;
        char symbol;
    };

    vector<OldMove> moveHistory;
    vector<optional<OldMove>> removedHistory;

public:
    InfinityBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    unique_ptr<bgf::Board<char>> clone() const override;
    vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

// AI player that checks for a winning move or a move that blocks the opponent.
class InfinityAIPlayer : public bgf::Player<char> {
private:
    char opponent_symbol() const;

public:
    InfinityAIPlayer(string name, char symbol);
    optional<bgf::Move<char>> choose_move() override;
};

class InfinityConsoleUI : public bgf::ConsoleUI<char> {
public:
    InfinityConsoleUI();

    array<shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
