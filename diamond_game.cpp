#include "Diamond_Game.h"
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <limits>

using namespace std;

// ==================== DiamondBoard ====================

DiamondBoard::DiamondBoard()
    : bgf::Board<char>(SIZE, SIZE, OUTSIDE) { // All cells are initially OUTSIDE 
    // A cell is inside the diamond if its distance from the center (3,3) is at most 3
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            if (abs(i - 3) + abs(j - 3) <= 3) {
                board[i][j] = BLANK; 
            }
        }
    }
}


bool DiamondBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();


    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = move.get_symbol();
    ++n_moves;
    return true;
}


int DiamondBoard::longest_line(char s, int dx, int dy) const {
    int best = 0;
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            if (board[i][j] != s) continue;

            
            int len = 0;
            int x = i, y = j;
            while (in_bounds(x, y) && board[x][y] == s) {
                ++len;
                x += dx;
                y += dy;
            }
            best = max(best, len);
        }
    }
    return best;
}

// a line of 4 in one direction AND a line of 3 in a different direction
bool DiamondBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    // horizontal, vertical, diagonal, anti-diagonal
    int dx[4] = { 0, 1, 1, 1 };
    int dy[4] = { 1, 0, 1, -1 };

    for (int a = 0; a < 4; ++a) {
        if (longest_line(s, dx[a], dy[a]) >= 4) {          // line of 4
            for (int b = 0; b < 4; ++b) {
                if (b != a && longest_line(s, dx[b], dy[b]) >= 3) { // line of 3, other direction
                    return true;
                }
            }
        }
    }
    return false;
}

bool DiamondBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == TOTAL_CELLS && !is_win(player);
}

vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char symbol) const {
    vector<bgf::Move<char>> moves;
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

// ==================== DiamondUI ====================

DiamondUI::DiamondUI()
    : bgf::ConsoleUI<char>(2) { 
}

array<shared_ptr<bgf::Player<char>>, 2> DiamondUI::setup_players() {
    auto create_player = [this](const string& label, char symbol)
        -> shared_ptr<bgf::Player<char>> {
        string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);


        if (type == bgf::PlayerType::AI) {
            display_message("Smart AI is not enabled for this game; using Random Computer.");
            type = bgf::PlayerType::RANDOM;
        }

        if (type == bgf::PlayerType::RANDOM) {
            return make_shared<bgf::RandomPlayer<char>>(name, symbol);
        }
        return make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}


optional<bgf::Move<char>> DiamondUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;

    cout << "\n" << player.get_name() << " (" << player.get_symbol()
         << "), enter row and column (0 to 6, cells with # are not playable): ";

    while (!(cin >> x >> y) || x < 0 || x > 6 || y < 0 || y > 6) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Enter two numbers between 0 and 6: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
