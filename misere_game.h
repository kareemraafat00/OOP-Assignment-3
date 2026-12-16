#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <optional>
#include <string>
using namespace std;

class MisereBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' '; 

    // A check method
    bool has_three(char s) const;

public:
    MisereBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;  
    bool is_lose(const bgf::Player<char>& player) const override; 
    bool is_draw(const bgf::Player<char>& player) const override;

    
    unique_ptr<bgf::Board<char>> clone() const override;
    vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class MisereMinimaxPlayer : public bgf::Player<char> {
private:
    char opponent_symbol() const;
    int minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const;

public:
    MisereMinimaxPlayer(string name, char symbol);

    optional<bgf::Move<char>> choose_move() override;
};


class MisereUI : public bgf::ConsoleUI<char> {
public:
    MisereUI();

    array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
