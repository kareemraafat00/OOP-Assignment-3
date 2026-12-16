#include "SUS_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>

// ==================== SUSBoard ====================

SUSBoard::SUSBoard()
    : bgf::Board<char>(3, 3, BLANK) {
}

// Counts the complete S-U-S lines (in any of the 4 directions) that contain cell (x,y).
// Called right after placing a letter, so every complete line found is a NEW one.
int SUSBoard::count_sus_through(int x, int y) const {
    static const int dirs[4][2] = { {0, 1}, {1, 0}, {1, 1}, {1, -1} };
    int total = 0;

    for (const auto& d : dirs) {
        int dx = d[0], dy = d[1];
        // (x,y) can be the 1st, 2nd or 3rd cell of the line
        for (int k = 0; k < 3; ++k) {
            int sx = x - k * dx, sy = y - k * dy;   // start of the line
            int ex = sx + 2 * dx, ey = sy + 2 * dy; // end of the line
            if (!in_bounds(sx, sy) || !in_bounds(ex, ey)) continue;

            if (board[sx][sy] == 'S' &&
                board[sx + dx][sy + dy] == 'U' &&
                board[ex][ey] == 'S') {
                ++total;
            }
        }
    }
    return total;
}

bool SUSBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) return false;
    if (sym != 'S' && sym != 'U') return false;

    board[x][y] = sym;
    ++n_moves;

    int points = count_sus_through(x, y);
    gained.push_back(points);
    (sym == 'S' ? score_s : score_u) += points;
    return true;
}

// Undo must be called in reverse order of the moves (as Minimax does).
bool SUSBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK || gained.empty()) return false;

    char sym = board[x][y];
    (sym == 'S' ? score_s : score_u) -= gained.back();
    gained.pop_back();

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

// The game only has a result when the board is full.
bool SUSBoard::is_win(const bgf::Player<char>& player) const {
    if (!is_full()) return false;
    char s = player.get_symbol();
    char other = (s == 'S') ? 'U' : 'S';
    return get_score(s) > get_score(other);
}

// Engine calls this for the active player: it means the OPPONENT has more points.
bool SUSBoard::is_lose(const bgf::Player<char>& player) const {
    if (!is_full()) return false;
    char s = player.get_symbol();
    char other = (s == 'S') ? 'U' : 'S';
    return get_score(s) < get_score(other);
}

bool SUSBoard::is_draw(const bgf::Player<char>& player) const {
    return is_full() && score_s == score_u;
}

std::unique_ptr<bgf::Board<char>> SUSBoard::clone() const {
    return std::make_unique<SUSBoard>(*this);
}

std::vector<bgf::Move<char>> SUSBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < columns; ++j)
            if (board[i][j] == BLANK)
                moves.emplace_back(i, j, symbol);
    return moves;
}

// ==================== SUSConsoleUI ====================

SUSConsoleUI::SUSConsoleUI(std::shared_ptr<const SUSBoard> b)
    : bgf::ConsoleUI<char>(3), board(std::move(b)) {
}

void SUSConsoleUI::display_board_matrix(const std::vector<std::vector<char>>& matrix) const {
    bgf::ConsoleUI<char>::display_board_matrix(matrix);
    if (board) {
        std::cout << "Score -> S: " << board->get_score('S')
                  << " | U: " << board->get_score('U') << "\n";
    }
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> SUSConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<SUSMinimaxPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player 1 (S)", 'S'),
        create_player("Player 2 (U)", 'U')
    };
}

std::optional<bgf::Move<char>> SUSConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), enter row and column (0 to 2): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }
    // Discard anything else typed on the same line, so it is not read as the next move
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    return bgf::Move<char>(x, y, player.get_symbol());
}

// ==================== SUSMinimaxPlayer ====================

SUSMinimaxPlayer::SUSMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

char SUSMinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 'S') ? 'U' : 'S';
}

int SUSMinimaxPlayer::minimax(SUSBoard& sim, bool is_maximizing) const {
    // Board full -> game over: score = my points - opponent points
    if (sim.get_n_moves() == sim.get_rows() * sim.get_columns())
        return sim.get_score(this->symbol) - sim.get_score(opponent_symbol());

    char who = is_maximizing ? this->symbol : opponent_symbol();
    int best = is_maximizing ? -1000 : 1000;

    for (const auto& move : sim.get_valid_moves(who)) {
        sim.update_board(move);
        int score = minimax(sim, !is_maximizing);
        sim.undo_move(move);
        best = is_maximizing ? std::max(best, score) : std::min(best, score);
    }
    return best;
}

std::optional<bgf::Move<char>> SUSMinimaxPlayer::choose_move() {
    // Copy of the real board (needs the SUSBoard type to read the scores)
    const SUSBoard* real = dynamic_cast<const SUSBoard*>(this->get_board_ptr());
    if (!real) return std::nullopt;
    SUSBoard sim(*real);

    int best_score = -1000;
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto& move : sim.get_valid_moves(this->symbol)) {
        sim.update_board(move);
        int score = minimax(sim, false);
        sim.undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }
    return best_move;
}
