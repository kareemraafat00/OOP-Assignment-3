#include "Misere_Game.h"
#include <algorithm>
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


bool MisereBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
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


unique_ptr<bgf::Board<char>> MisereBoard::clone() const {
    return make_unique<MisereBoard>(*this);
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

// ==================== MisereMinimaxPlayer ====================

MisereMinimaxPlayer::MisereMinimaxPlayer(string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

char MisereMinimaxPlayer::opponent_symbol() const {
    return (symbol == 'X') ? 'O' : 'X';
}

// Full minimax (a 3x3 board is small enough to search the whole game).
// Remember: in Misere the player who makes three in a line LOSES.
int MisereMinimaxPlayer::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const {
    bgf::Player<char> opponent("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_lose(*this)) return depth - 10;      // we made three, we lose
    if (sim_board.is_lose(opponent)) return 10 - depth;   // the opponent made three, they lose
    if (sim_board.is_draw(*this)) return 0;

    int best_score = is_maximizing ? numeric_limits<int>::min() : numeric_limits<int>::max();
    char mover = is_maximizing ? symbol : opponent_symbol();

    for (const auto& next_move : sim_board.get_valid_moves(mover)) {
        sim_board.update_board(next_move);
        int score = minimax(sim_board, depth + 1, !is_maximizing);
        sim_board.undo_move(next_move);

        best_score = is_maximizing ? max(best_score, score) : min(best_score, score);
    }
    return best_score;
}

optional<bgf::Move<char>> MisereMinimaxPlayer::choose_move() {
    const bgf::Board<char>* board = get_board_ptr();
    if (!board) return nullopt;

    // Work on a copy so the real board is never touched
    unique_ptr<bgf::Board<char>> sim_board = board->clone();
    if (!sim_board) return nullopt;

    vector<bgf::Move<char>> candidates = sim_board->get_valid_moves(symbol);
    if (candidates.empty()) return nullopt;

    int best_score = numeric_limits<int>::min();
    optional<bgf::Move<char>> best_move = nullopt;

    for (const auto& candidate : candidates) {
        sim_board->update_board(candidate);
        int score = minimax(*sim_board, 1, false);  // after our move it is the opponent's turn
        sim_board->undo_move(candidate);

        if (score > best_score) {
            best_score = score;
            best_move = candidate;
        }
    }
    return best_move;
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
            return make_shared<MisereMinimaxPlayer>(name, symbol);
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
