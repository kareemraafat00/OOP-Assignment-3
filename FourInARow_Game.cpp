#include "FourInARow_Game.h"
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
            // Smart AI for Four-in-a-row is not written yet -> temporary fallback
            display_message("Smart AI is not available for Four-in-a-row yet, using Random Computer.");
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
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
    // Row is a placeholder (0): the board computes the real row from the column.
    return bgf::Move<char>(0, col, player.get_symbol());
}
