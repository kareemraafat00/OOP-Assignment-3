#include "FourByFour_Game.h"
#include <iostream>
#include <cstdlib>
#include <algorithm>
#include <limits>
#include <limits>
#include <random>
#include <utility>

using namespace std;

FourByFourBoard::FourByFourBoard()
    : bgf::Board<char>(4, 4, BLANK) {
    // The assignment diagram gives each player four tokens on opposite edges.
    board[0] = {'O', 'X', 'O', 'X'};
    board[3] = {'X', 'O', 'X', 'O'};
}

bool FourByFourBoard::update_board(const bgf::Move<char>& move) {
    if (!move.has_origin()) {
        return false;
    }

    int toX = move.get_x();
    int toY = move.get_y();
    auto origin = move.get_origin();
    int fromX = origin->first;
    int fromY = origin->second;
    char sym = move.get_symbol();

    // A token must belong to the player and move one square horizontally or vertically.
    if (!in_bounds(fromX, fromY) || !in_bounds(toX, toY)) {
        return false;
    }
    if (board[fromX][fromY] != sym || board[toX][toY] != BLANK) {
        return false;
    }
    if (abs(fromX - toX) + abs(fromY - toY) != 1) {
        return false;
    }

    board[fromX][fromY] = BLANK;
    board[toX][toY] = sym;
    ++n_moves;
    return true;
}

// Move the token back to its original cell when the engine requests an undo.
bool FourByFourBoard::undo_move(const bgf::Move<char>& move) {
    if (!move.has_origin()) {
        return false;
    }

    int toX = move.get_x();
    int toY = move.get_y();
    auto origin = move.get_origin();
    int fromX = origin->first;
    int fromY = origin->second;
    char sym = move.get_symbol();

    if (!in_bounds(fromX, fromY) || !in_bounds(toX, toY)) {
        return false;
    }
    if (board[toX][toY] != sym || board[fromX][fromY] != BLANK) {
        return false;
    }

    board[toX][toY] = BLANK;
    board[fromX][fromY] = sym;
    --n_moves;
    return true;
}

// Three matching tokens in any straight line are enough to win.
bool FourByFourBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    // Check every group of three neighboring cells in rows and columns.
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 2; ++j) {
            if (board[i][j] == s && board[i][j + 1] == s && board[i][j + 2] == s) {
                return true;
            }
            if (board[j][i] == s && board[j + 1][i] == s && board[j + 2][i] == s) {
                return true;
            }
        }
    }

    // Check diagonal groups of three in both directions.
    for (int i = 0; i < 2; ++i) {
        for (int j = 0; j < 2; ++j) {
            if (board[i][j] == s && board[i + 1][j + 1] == s && board[i + 2][j + 2] == s) {
                return true;
            }
            if (board[i][j + 2] == s && board[i + 1][j + 1] == s && board[i + 2][j] == s) {
                return true;
            }
        }
    }

    return false;
}

bool FourByFourBoard::is_draw(const bgf::Player<char>& player) const {
    // If the next player has no legal move, the game cannot continue.
    char opponent = (player.get_symbol() == 'X') ? 'O' : 'X';
    return get_valid_moves(opponent).empty();
}

unique_ptr<bgf::Board<char>> FourByFourBoard::clone() const {
    return make_unique<FourByFourBoard>(*this);
}

vector<bgf::Move<char>> FourByFourBoard::get_valid_moves(char symbol) const {
    vector<bgf::Move<char>> moves;
    const int dx[] = {-1, 1, 0, 0};
    const int dy[] = {0, 0, -1, 1};

    // Each legal move stores both the destination and the token's starting position.
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] != symbol) {
                continue;
            }

            for (int d = 0; d < 4; ++d) {
                int newX = i + dx[d];
                int newY = j + dy[d];

                if (in_bounds(newX, newY) && board[newX][newY] == BLANK) {
                    moves.emplace_back(newX, newY, symbol, i, j);
                }
            }
        }
    }

    return moves;
}

FourByFourMinimaxPlayer::FourByFourMinimaxPlayer(string name, char symbol)
    : bgf::Player<char>(move(name), symbol, bgf::PlayerType::AI) {
}

// Minimax evaluates wins for the player who made the previous move.
// The depth limit prevents long movement cycles from making the search unbounded.
int FourByFourMinimaxPlayer::minimax(
    bgf::Board<char>& sim_board, int depth, bool is_maximizing) const {

    const char otherSymbol = (symbol == 'X') ? 'O' : 'X';
    bgf::Player<char> self(name, symbol, bgf::PlayerType::AI);
    bgf::Player<char> opponent("Opponent", otherSymbol, bgf::PlayerType::HUMAN);
    const bgf::Player<char>& previousMover = is_maximizing ? opponent : self;

    if (sim_board.is_win(previousMover)) {
        return is_maximizing ? depth - 10 : 10 - depth;
    }
    if (sim_board.is_draw(previousMover) || depth == MAX_DEPTH) {
        return 0;
    }

    const char currentSymbol = is_maximizing ? symbol : otherSymbol;
    vector<bgf::Move<char>> moves = sim_board.get_valid_moves(currentSymbol);
    if (moves.empty()) return 0;

    int bestScore = is_maximizing
        ? numeric_limits<int>::min() : numeric_limits<int>::max();

    for (const auto& move : moves) {
        if (!sim_board.update_board(move)) continue;
        int score = minimax(sim_board, depth + 1, !is_maximizing);
        sim_board.undo_move(move);
        bestScore = is_maximizing ? max(bestScore, score) : min(bestScore, score);
    }
    return bestScore;
}

optional<bgf::Move<char>> FourByFourMinimaxPlayer::choose_move() {
    const bgf::Board<char>* currentBoard = get_board_ptr();
    if (!currentBoard) return nullopt;

    unique_ptr<bgf::Board<char>> simBoard = currentBoard->clone();
    if (!simBoard) return nullopt;

    vector<bgf::Move<char>> candidates = simBoard->get_valid_moves(symbol);
    if (candidates.empty()) return nullopt;

    int bestScore = numeric_limits<int>::min();
    vector<bgf::Move<char>> bestMoves;

    for (const auto& move : candidates) {
        if (!simBoard->update_board(move)) continue;
        int score = minimax(*simBoard, 1, false);
        simBoard->undo_move(move);

        if (score > bestScore) {
            bestScore = score;
            bestMoves.clear();
        }
        if (score == bestScore) bestMoves.push_back(move);
    }

    if (bestMoves.empty()) return nullopt;
    uniform_int_distribution<int> dist(0, static_cast<int>(bestMoves.size()) - 1);
    return bestMoves[dist(rng)];
}

FourByFourConsoleUI::FourByFourConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

array<shared_ptr<bgf::Player<char>>, 2> FourByFourConsoleUI::setup_players() {
    auto create_player = [this](const string& label, char symbol)
        -> shared_ptr<bgf::Player<char>> {
        string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return make_shared<FourByFourMinimaxPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {create_player("Player X", 'X'), create_player("Player O", 'O')};
}

optional<bgf::Move<char>> FourByFourConsoleUI::get_human_move(
    const bgf::Player<char>& player) {
    int fromX, fromY, toX, toY;
    const bgf::Board<char>* currentBoard = player.get_board_ptr();

    if (!currentBoard) {
        return nullopt;
    }

    cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter from-row from-column to-row to-column (0 to 3): ";

    while (true) {
        if (!(cin >> fromX >> fromY >> toX >> toY) ||
            fromX < 0 || fromX > 3 || fromY < 0 || fromY > 3 ||
            toX < 0 || toX > 3 || toY < 0 || toY > 3) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Enter four numbers between 0 and 3: ";
            continue;
        }

        auto moves = currentBoard->get_valid_moves(player.get_symbol());
        for (const auto& move : moves) {
            auto origin = move.get_origin();
            if (origin && origin->first == fromX && origin->second == fromY &&
                move.get_x() == toX && move.get_y() == toY) {
                return move;
            }
        }

        cout << "Illegal move. Choose one of your tokens and an adjacent empty cell: ";
    }
}
