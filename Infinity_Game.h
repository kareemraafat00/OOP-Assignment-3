#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

class InfinityBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';

    struct OldMove {
        int x;
        int y;
        char symbol;
    };

    std::vector<OldMove> moveHistory;
    std::vector<std::optional<OldMove>> removedHistory;

public:
    InfinityBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class InfinityAIPlayer : public bgf::Player<char> {
private:
    char opponent_symbol() const;

public:
    InfinityAIPlayer(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};

class InfinityConsoleUI : public bgf::ConsoleUI<char> {
public:
    InfinityConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
