#include "Misere_Game.h"
#include <iostream>
#include <limits>

using namespace std;

// ==================== MisereBoard ====================

MisereBoard::MisereBoard()
    : bgf::Board<char>(3, 3, BLANK) {
}


bool MisereBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false; // invalid move
    }

    board[x][y] = move.get_symbol();
    ++n_moves;
    return true;
}


bool MisereBoard::has_three(char s) const {
    for (int i = 0; i < 3; ++i) {
        if (board[i][0] == s && board[i][1] == s && board[i][2] == s) return true; // row i
        if (board[0][i] == s && board[1][i] == s && board[2][i] == s) return true; // column i
    }
    if (board[0][0] == s && board[1][1] == s && board[2][2] == s) return true; // main diagonal
    if (board[0][2] == s && board[1][1] == s && board[2][0] == s) return true; // anti diagonal
    return false;
}


bool MisereBoard::is_win(const bgf::Player<char>& player) const {
    return false;
}

// The player who made 3 in a line loses
bool MisereBoard::is_lose(const bgf::Player<char>& player) const {
    return has_three(player.get_symbol());
}


bool MisereBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !has_three(player.get_symbol());
}


vector<bgf::Move<char>> MisereBoard::get_valid_moves(char symbol) const {
    vector<bgf::Move<char>> moves;
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

// ==================== MisereUI ====================

MisereUI::MisereUI()
    : bgf::ConsoleUI<char>(3) { 
}

array<shared_ptr<bgf::Player<char>>, 2> MisereUI::setup_players() {
    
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


optional<bgf::Move<char>> MisereUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;

    cout << "\n" << player.get_name() << " (" << player.get_symbol()
         << "), enter row and column (0 to 2): ";

    
    while (!(cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
