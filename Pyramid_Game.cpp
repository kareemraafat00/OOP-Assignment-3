#include "Pyramid_Game.h"
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <limits>
#include <limits>
#include <random>
#include <utility>

using namespace std;

PyramidBoard::PyramidBoard()
    : bgf::Board<char>(3, 5, OUTSIDE) {
    // Only these nine positions belong to the pyramid.
    board[0][2] = BLANK;
    for (int j = 1; j <= 3; ++j) {
        board[1][j] = BLANK;
    }
    for (int j = 0; j < 5; ++j) {
        board[2][j] = BLANK;
    }
}

// The matrix contains unused positions outside the pyramid, marked with OUTSIDE.
bool PyramidBoard::is_playable(int x, int y) const {
    return in_bounds(x, y) && board[x][y] != OUTSIDE;
}

bool PyramidBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!is_playable(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = move.get_symbol();
    ++n_moves;
    return true;
}

bool PyramidBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!is_playable(x, y) || board[x][y] != move.get_symbol()) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

// Check the seven winning lines that are possible on this pyramid shape.
bool PyramidBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    // The winning lines follow the horizontal and diagonal lines in the pyramid.
    const int lines[7][3][2] = {
        {{1, 1}, {1, 2}, {1, 3}},
        {{2, 0}, {2, 1}, {2, 2}},
        {{2, 1}, {2, 2}, {2, 3}},
        {{2, 2}, {2, 3}, {2, 4}},
        {{0, 2}, {1, 1}, {2, 0}},
        {{0, 2}, {1, 2}, {2, 2}},
        {{0, 2}, {1, 3}, {2, 4}}
    };

    for (const auto& line : lines) {
        if (board[line[0][0]][line[0][1]] == s &&
            board[line[1][0]][line[1][1]] == s &&
            board[line[2][0]][line[2][1]] == s) {
            return true;
        }
    }

    return false;
}

bool PyramidBoard::is_draw(const bgf::Player<char>&) const {
    return n_moves == 9;
}

unique_ptr<bgf::Board<char>> PyramidBoard::clone() const {
    return make_unique<PyramidBoard>(*this);
}

vector<bgf::Move<char>> PyramidBoard::get_valid_moves(char symbol) const {
    vector<bgf::Move<char>> moves;

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (is_playable(i, j) && board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }

    return moves;
}

PyramidMinimaxPlayer::PyramidMinimaxPlayer(string name, char symbol)
    : bgf::Player<char>(move(name), symbol, bgf::PlayerType::AI) {
}

// The pyramid has nine playable cells, so Minimax can search to the end.
int PyramidMinimaxPlayer::minimax(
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

optional<bgf::Move<char>> PyramidMinimaxPlayer::choose_move() {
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

PyramidConsoleUI::PyramidConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

void PyramidConsoleUI::display_board_matrix(const vector<vector<char>>& matrix) const {
    if (matrix.size() != 3 || matrix[0].size() != 5) {
        return;
    }

    // Keep every column number directly above its matching cell.
    cout << "\n       ";
    for (int j = 0; j < 5; ++j) {
        cout << setw(5) << j;
    }
    cout << "\n\n";

    for (int i = 0; i < 3; ++i) {
        cout << "       ";
        int firstColumn = 2 - i;
        int lastColumn = 2 + i;

        for (int j = 0; j < firstColumn; ++j) {
            cout << "     ";
        }

        for (int j = firstColumn; j <= lastColumn; ++j) {
            string cell = "[";
            cell += matrix[i][j];
            cell += "]";
            cout << setw(5) << cell;
        }
        cout << "\n\n";
    }
}

array<shared_ptr<bgf::Player<char>>, 2> PyramidConsoleUI::setup_players() {
    auto create_player = [this](const string& label, char symbol)
        -> shared_ptr<bgf::Player<char>> {
        string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return make_shared<PyramidMinimaxPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {create_player("Player X", 'X'), create_player("Player O", 'O')};
}

// Accept only cells that are part of the pyramid and are still empty.
optional<bgf::Move<char>> PyramidConsoleUI::get_human_move(
    const bgf::Player<char>& player) {
    int x, y;
    const bgf::Board<char>* currentBoard = player.get_board_ptr();

    if (!currentBoard) {
        return nullopt;
    }

    cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter row and column (row 0-2, column 0-4): ";

    while (true) {
        if (!(cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 4) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid coordinates. Try again: ";
            continue;
        }

        auto moves = currentBoard->get_valid_moves(player.get_symbol());
        for (const auto& move : moves) {
            if (move.get_x() == x && move.get_y() == y) {
                return move;
            }
        }

        cout << "That cell is outside the pyramid or already occupied. Try again: ";
    }
}
