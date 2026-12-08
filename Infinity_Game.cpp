#include "Infinity_Game.h"
#include <iostream>
#include <limits>
#include <random>
#include <utility>

using namespace std;

// InfinityBoard

InfinityBoard::InfinityBoard()
    : bgf::Board<char>(3, 3, BLANK) {
}

bool InfinityBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    optional<OldMove> removed = nullopt;

    // Remove the oldest mark after the first six moves.
    if (moveHistory.size() == 6) {
        OldMove old = moveHistory.front();
        board[old.x][old.y] = BLANK;
        moveHistory.erase(moveHistory.begin());
        removed = old;
    }

    board[x][y] = sym;
    moveHistory.push_back({x, y, sym});
    removedHistory.push_back(removed);
    ++n_moves;

    return true;
}

// Undo the last move and restore the old mark if that move caused one to disappear.
bool InfinityBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (moveHistory.empty() || removedHistory.empty()) {
        return false;
    }

    OldMove last = moveHistory.back();

    if (last.x != x || last.y != y || last.symbol != move.get_symbol()) {
        return false;
    }

    board[x][y] = BLANK;
    moveHistory.pop_back();

    if (removedHistory.back().has_value()) {
        OldMove old = *removedHistory.back();
        board[old.x][old.y] = old.symbol;
        moveHistory.insert(moveHistory.begin(), old);
    }

    removedHistory.pop_back();
    --n_moves;

    return true;
}

// A player wins by completing any row, column, or diagonal.
bool InfinityBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    for (int i = 0; i < 3; ++i) {
        if ((board[i][0] == s && board[i][1] == s && board[i][2] == s) ||
            (board[0][i] == s && board[1][i] == s && board[2][i] == s)) {
            return true;
        }
    }

    return (board[0][0] == s && board[1][1] == s && board[2][2] == s) ||
        (board[0][2] == s && board[1][1] == s && board[2][0] == s);
}

bool InfinityBoard::is_draw(const bgf::Player<char>& player) const {
    return false;
}

unique_ptr<bgf::Board<char>> InfinityBoard::clone() const {
    return make_unique<InfinityBoard>(*this);
}

// Return every currently empty cell as a possible move.
vector<bgf::Move<char>> InfinityBoard::get_valid_moves(char symbol) const {
    vector<bgf::Move<char>> moves;

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }

    return moves;
}

// InfinityAIPlayer

InfinityAIPlayer::InfinityAIPlayer(string name, char symbol)
    : bgf::Player<char>(move(name), symbol, bgf::PlayerType::AI) {
}

char InfinityAIPlayer::opponent_symbol() const {
    return (symbol == 'X') ? 'O' : 'X';
}

optional<bgf::Move<char>> InfinityAIPlayer::choose_move() {
    const bgf::Board<char>* currentBoard = get_board_ptr();

    if (!currentBoard) {
        return nullopt;
    }

    vector<bgf::Move<char>> moves = currentBoard->get_valid_moves(symbol);

    if (moves.empty()) {
        return nullopt;
    }

    unique_ptr<bgf::Board<char>> testBoard = currentBoard->clone();

    if (!testBoard) {
        return nullopt;
    }

    bgf::Player<char> self(name, symbol, bgf::PlayerType::AI);
    bgf::Player<char> opponent("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    // Try to win first, then block the other player.
    for (const auto& move : moves) {
        testBoard = currentBoard->clone();
        if (testBoard->update_board(move) && testBoard->is_win(self)) {
            return move;
        }
    }

    for (const auto& move : moves) {
        testBoard = currentBoard->clone();
        bgf::Move<char> opponentMove(move.get_x(), move.get_y(), opponent_symbol());

        if (testBoard->update_board(opponentMove) && testBoard->is_win(opponent)) {
            return move;
        }
    }

    static mt19937 rng(random_device{}());
    uniform_int_distribution<int> dist(0, static_cast<int>(moves.size()) - 1);

    return moves[dist(rng)];
}

// InfinityConsoleUI

InfinityConsoleUI::InfinityConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

array<shared_ptr<bgf::Player<char>>, 2> InfinityConsoleUI::setup_players() {
    auto create_player = [this](const string& label, char symbol)
        -> shared_ptr<bgf::Player<char>> {
        string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return make_shared<InfinityAIPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

optional<bgf::Move<char>> InfinityConsoleUI::get_human_move(
    const bgf::Player<char>& player) {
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
