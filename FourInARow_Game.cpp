#include "FourInARow_Game.h"
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <limits>

// ==================== FourInARowBoard ====================

FourInARowBoard::FourInARowBoard()
    : bgf::Board<char>(6, 7, BLANK) {
}

// Row 0 is the TOP of the board, row 5 is the bottom.
int FourInARowBoard::landing_row(int col) const {
    for (int r = rows - 1; r >= 0; --r)
        if (board[r][col] == BLANK) return r;
    return -1;
}

// Only the column (move.get_y()) matters; the row in the move is ignored and recomputed.
bool FourInARowBoard::update_board(const bgf::Move<char>& move) {
    int col = move.get_y();
    if (col < 0 || col >= columns) return false;

    int row = landing_row(col);
    if (row == -1) return false;           // column is full

    board[row][col] = move.get_symbol();
    ++n_moves;
    return true;
}

// Removes the top-most piece of the column.
bool FourInARowBoard::undo_move(const bgf::Move<char>& move) {
    int col = move.get_y();
    if (col < 0 || col >= columns) return false;

    for (int r = 0; r < rows; ++r) {
        if (board[r][col] != BLANK) {
            board[r][col] = BLANK;
            --n_moves;
            return true;
        }
    }
    return false;                          // column was empty
}

bool FourInARowBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();
    static const int dirs[4][2] = { {0, 1}, {1, 0}, {1, 1}, {1, -1} };

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (board[r][c] != s) continue;

            for (const auto& d : dirs) {
                int count = 1;
                while (count < WIN_LENGTH) {
                    int nr = r + d[0] * count;
                    int nc = c + d[1] * count;
                    if (!in_bounds(nr, nc) || board[nr][nc] != s) break;
                    ++count;
                }
                if (count == WIN_LENGTH) return true;
            }
        }
    }
    return false;
}

bool FourInARowBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == rows * columns && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> FourInARowBoard::clone() const {
    return std::make_unique<FourInARowBoard>(*this);
}

// One valid move per non-full column (at its landing row).
std::vector<bgf::Move<char>> FourInARowBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int c = 0; c < columns; ++c) {
        int r = landing_row(c);
        if (r != -1) moves.emplace_back(r, c, symbol);
    }
    return moves;
}

// ==================== FourInARowConsoleUI ====================

FourInARowConsoleUI::FourInARowConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FourInARowConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<FourInARowMinimaxPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> FourInARowConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int col;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), choose a column (0 to 6): ";

    while (!(std::cin >> col) || col < 0 || col > 6) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter a number between 0 and 6: ";
    }
    // Discard anything else typed on the same line (e.g. "0 0"), so it is not read as the next move
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    // Row is a placeholder (0): the board computes the real row from the column.
    return bgf::Move<char>(0, col, player.get_symbol());
}

// ==================== FourInARowMinimaxPlayer ====================

FourInARowMinimaxPlayer::FourInARowMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

char FourInARowMinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

// 'depth' = how many moves we may still look ahead.
int FourInARowMinimaxPlayer::minimax(bgf::Board<char>& sim, int depth, bool is_maximizing) const {
    bgf::Player<char> me(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    // Faster wins score higher (depth is bigger when the win comes earlier)
    if (sim.is_win(me))  return 100 + depth;
    if (sim.is_win(opp)) return -100 - depth;
    if (sim.get_n_moves() == sim.get_rows() * sim.get_columns()) return 0;   // draw
    if (depth == 0) return 0;                                                // looked far enough

    char who = is_maximizing ? this->symbol : opponent_symbol();
    int best = is_maximizing ? -1000 : 1000;

    for (const auto& move : sim.get_valid_moves(who)) {
        sim.update_board(move);
        int score = minimax(sim, depth - 1, !is_maximizing);
        sim.undo_move(move);
        best = is_maximizing ? std::max(best, score) : std::min(best, score);
    }
    return best;
}

std::optional<bgf::Move<char>> FourInARowMinimaxPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim = board->clone();
    if (!sim) return std::nullopt;

    int centre = sim->get_columns() / 2;
    int best_score = -1000;
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto& move : sim->get_valid_moves(this->symbol)) {
        sim->update_board(move);
        int score = minimax(*sim, SEARCH_DEPTH - 1, false);
        sim->undo_move(move);

        // Better score wins; on a tie prefer the column closer to the middle
        bool closer = best_move && std::abs(move.get_y() - centre) < std::abs(best_move->get_y() - centre);
        if (score > best_score || (score == best_score && closer)) {
            best_score = score;
            best_move = move;
        }
    }
    return best_move;
}
