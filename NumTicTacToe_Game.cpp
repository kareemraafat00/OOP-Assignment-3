#include "NumTicTacToe_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>

// ==================== NumBoard ====================

NumBoard::NumBoard() // constructor initializes the board with 3 rows, 3 columns, and sets all cells to BLANK (0)
    : bgf::Board<int>(3, 3, BLANK)
{
}

bool NumBoard::update_board(const bgf::Move<int> &move)
{
    int x = move.get_x();
    int y = move.get_y();
    int num = move.get_symbol(); // Number chosen for this move

    // Reject out-of-bounds coordinates or non-empty cells
    if (!in_bounds(x, y) || board[x][y] != BLANK)
    {
        return false;
    }

    // Reject numbers outside 1..9 or already used
    if (num < 1 || num > 9 || used[num])
    {
        return false;
    }

    // Player 1 (even n_moves: 0, 2, 4...) plays odd numbers; Player 2 plays even numbers
    bool is_odd_turn = (n_moves % 2 == 0); // asks if it is odd player turn
    bool is_odd_num = (num % 2 != 0);      // asks if it is an odd number

    if (is_odd_turn != is_odd_num) // they both have to be True
        return false;

    // Place number and update game tracking state
    board[x][y] = num;
    used[num] = true;
    ++n_moves;
    return true;
}

bool NumBoard::is_win(const bgf::Player<int> &player) const
{
    // Check all 3 rows and 3 columns
    for (int i = 0; i < 3; ++i)
    {
        if (board[i][0] != BLANK && board[i][1] != BLANK && board[i][2] != BLANK &&
            board[i][0] + board[i][1] + board[i][2] == 15)
        {
            return true;
        }

        if (board[0][i] != BLANK && board[1][i] != BLANK && board[2][i] != BLANK &&
            board[0][i] + board[1][i] + board[2][i] == 15)
        {
            return true;
        }
    }

    // Check main diagonal
    if (board[0][0] != BLANK && board[1][1] != BLANK && board[2][2] != BLANK &&
        board[0][0] + board[1][1] + board[2][2] == 15)
    {
        return true;
    }

    // Check anti-diagonal
    if (board[0][2] != BLANK && board[1][1] != BLANK && board[2][0] != BLANK &&
        board[0][2] + board[1][1] + board[2][0] == 15)
    {
        return true;
    }

    // No winning line found yet
    return false;
}

bool NumBoard::is_draw(const bgf::Player<int> &player) const
{
    // Draw happens when all 9 cells are filled and nobody won
    return (n_moves == 9) && !is_win(player);
}

vector<bgf::Move<int>> NumBoard::get_valid_moves(int symbol) const
{
    vector<bgf::Move<int>> moves; // vector for all valid moves

    bool want_odd = (symbol % 2 != 0);

    for (int num = 1; num <= 9; ++num)
    {
        if (used[num])
            continue; // skip already used numbers

        if ((num % 2 != 0) != want_odd)
            continue; // that means if the number is odd and the player wants even, or vice versa, skip it

        for (int x = 0; x < 3; ++x)
        {
            for (int y = 0; y < 3; ++y)
            {
                if (board[x][y] == BLANK)
                    moves.emplace_back(x, y, num); // add valid move to the moves vector
            }
        }
    }

    return moves; // return all valid moves for the current player
}


// ==================== NumUI ====================

NumUI::NumUI()
    : bgf::ConsoleUI<int>(3) {} // call the base class constructor with cell width 3



array<shared_ptr<bgf::Player<int>>, 2> NumUI::setup_players()
{
    auto create_player = [this](const std::string &label, int symbol) -> shared_ptr<bgf::Player<int>>
    {
        string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::AI) {
            display_message("Smart AI is not enabled for this game; using Random Computer.");
            type = bgf::PlayerType::RANDOM;
        }

        if (type == bgf::PlayerType::RANDOM) {
            return std::make_shared<bgf::RandomPlayer<int>>(name, symbol);
        }

        return std::make_shared<bgf::Player<int>>(name, symbol, bgf::PlayerType::HUMAN);
    };

    return 
    {
        create_player("Player 1 (Odd)", 1),
        create_player("Player 2 (Even)", 2)
    };
}


optional<bgf::Move<int>> NumUI::get_human_move(const bgf::Player<int>& player)
{
    int x, y, num;

    string hint = (player.get_symbol() % 2 != 0) ? "odd: 1,3,5,7,9" : "even: 2,4,6,8";

    cout << "\n" << player.get_name() << " (" << hint
              << "), enter row (0..2), col (0..2), and number (1..9): ";

    // Repeat until input is valid numbers in range
    while (!(std::cin >> x >> y >> num) || x < 0 || x > 2 || y < 0 || y > 2 || num < 1 || num > 9) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return bgf::Move<int>(x, y, num); // Return the move

}
