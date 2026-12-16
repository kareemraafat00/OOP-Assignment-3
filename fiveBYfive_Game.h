#pragma once


#include "BoardGame_Framework.h" 
#include <memory>
#include <optional>
#include <random>
#include <string>
#include <vector>
using namespace std;


class fiveBYfiveBoard : public bgf::Board<char>
{
private:
    static constexpr char BLANK = ' ';
    
public:
    fiveBYfiveBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;

    // Count all horizontal, vertical, and diagonal 3-in-a-row lines
    int count_three_in_a_row(char sym) const;
    
    vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};


class fiveBYfiveMinimaxPlayer : public bgf::Player<char>
{
private:
    static constexpr int MAX_DEPTH = 3;  // how many moves ahead the AI looks
    mt19937 rng{ random_device{}() };

    char opponent_symbol() const;
    int minimax(fiveBYfiveBoard& sim_board, int depth, bool is_maximizing) const;

public:
    fiveBYfiveMinimaxPlayer(string name, char symbol);

    optional<bgf::Move<char>> choose_move() override;
};


class fiveBYfiveUI : public bgf::ConsoleUI<char>
{
public:
    fiveBYfiveUI();

    array<shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;

};
