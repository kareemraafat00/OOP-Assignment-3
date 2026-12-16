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


bool DiamondBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    // Only a cell that really holds a symbol can be undone (not empty, not outside the diamond)
    if (!in_bounds(x, y) || board[x][y] == BLANK || board[x][y] == OUTSIDE) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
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

unique_ptr<bgf::Board<char>> DiamondBoard::clone() const {
    return make_unique<DiamondBoard>(*this);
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

// ==================== DiamondMinimaxPlayer ====================

DiamondMinimaxPlayer::DiamondMinimaxPlayer(string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

char DiamondMinimaxPlayer::opponent_symbol() const {
    return (symbol == 'X') ? 'O' : 'X';
}

// The diamond has 25 empty cells, so searching the whole game would take far too long.
// The AI only looks MAX_DEPTH moves ahead: it scores a win for itself, a win for the
// opponent, or 0 if nobody has won yet.
int DiamondMinimaxPlayer::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const {
    bgf::Player<char> opponent("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    // Faster wins score higher (10 - depth), and later losses score higher than early ones
    if (sim_board.is_win(*this)) return 10 - depth;
    if (sim_board.is_win(opponent)) return depth - 10;
    if (sim_board.is_draw(*this) || depth == depth_limit) return 0;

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

optional<bgf::Move<char>> DiamondMinimaxPlayer::choose_move() {
    const bgf::Board<char>* board = get_board_ptr();
    if (!board) return nullopt;

    // Work on a copy so the real board is never touched
    unique_ptr<bgf::Board<char>> sim_board = board->clone();
    if (!sim_board) return nullopt;

    vector<bgf::Move<char>> candidates = sim_board->get_valid_moves(symbol);
    if (candidates.empty()) return nullopt;

    // Early in the game look a few moves ahead; near the end search until the game is over
    int empty_cells = static_cast<int>(candidates.size());
    depth_limit = (empty_cells <= FULL_SEARCH_CELLS) ? empty_cells + 1 : MAX_DEPTH;

    int best_score = numeric_limits<int>::min();
    vector<bgf::Move<char>> best_moves;

    for (const auto& candidate : candidates) {
        sim_board->update_board(candidate);
        int score = minimax(*sim_board, 1, false);  // after our move it is the opponent's turn
        sim_board->undo_move(candidate);

        if (score > best_score) {
            best_score = score;
            best_moves.clear();
        }
        if (score == best_score) {
            best_moves.push_back(candidate);
        }
    }

    // Most moves usually have the same score (0), so pick one of the best at random
    uniform_int_distribution<int> dist(0, static_cast<int>(best_moves.size()) - 1);
    return best_moves[dist(rng)];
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
            return make_shared<DiamondMinimaxPlayer>(name, symbol);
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
