#include "fiveBYfive_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>



// ==================== fiveBYfiveBoard ====================


fiveBYfiveBoard::fiveBYfiveBoard()
    : bgf::Board<char>(5, 5, BLANK)
{    
}


bool fiveBYfiveBoard::update_board(const bgf::Move<char>& move)
{
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    // Stop after 24 moves or reject invalid/occupied cells
    if (n_moves >= 24 || !in_bounds(x, y) || board[x][y] != BLANK) 
        return false;
    
    board[x][y] = sym;  // place the symbol on the board
    ++n_moves;  // update the moves counter
    return true;
}

bool fiveBYfiveBoard::undo_move(const bgf::Move<char>& move)
{
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK)
        return false;

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

// Count all horizontal, vertical, and diagonal 3-in-a-row lines
int fiveBYfiveBoard::count_three_in_a_row(char sym) const
{

    int count = 0;

    for(int i = 0; i < 5; ++i)  // for loop to iterate through each row
    {
        for(int j = 0; j < 5; ++j)  // for loop to iterate through each column
        {

            if (sym == BLANK) continue;  // Skip cells without sym

            // j <= 2 ensures we don't go out of bounds when checking j+1 and j+2  
            if(j <= 2 && board[i][j + 1] == sym && board[i][j + 2] == sym)  // check horizontal
                ++count;  


            // i <= 2 ensures we don't go out of bounds when checking i+1 and i+2
            if(i <= 2 && board[i+1][j] == sym && board[i +2][j] == sym)  // check vertical 
                ++count; 

            
            if(i <= 2 && j <= 2 && board[i + 1][j + 1] == sym && board[i + 2][j + 2] == sym)  // check main diagonal 
                ++count; 


            // we did this beacause we need to check the diagonal from top right to bottom left, so we decrement j instead of incrementing it
            if(i <= 2 && j >= 2 && board[i + 1] [j - 1] == sym && board[i + 2][j - 2] == sym)  // check anti-diagonal 
                ++count;  
        }
    }

    return count;
}


bool fiveBYfiveBoard::is_win(const bgf::Player<char>& player) const
{
    if(n_moves < 24) // game ends after 24 moves 
        return false;

    char sym = player.get_symbol();
    char opp_sym = (sym == 'X') ? 'O' : 'X';  // Determine the opponent's symbol

    return count_three_in_a_row(sym) > count_three_in_a_row(opp_sym); 

}



bool fiveBYfiveBoard::is_draw(const bgf::Player<char>& player) const
{
    if(n_moves < 24) // game ends after 24 moves 
        return false;

    char sym = player.get_symbol();
    char opp_sym = (sym == 'X') ? 'O' : 'X'; 

    return count_three_in_a_row(sym) == count_three_in_a_row(opp_sym); 
} 


bool fiveBYfiveBoard::is_lose(const bgf::Player<char>& player) const
{
    if(n_moves < 24) // game ends after 24 moves 
        return false;

    char sym = player.get_symbol();
    char opp_sym = (sym == 'X') ? 'O' : 'X';  

    return count_three_in_a_row(sym) < count_three_in_a_row(opp_sym); 
}



vector<bgf::Move<char>> fiveBYfiveBoard::get_valid_moves(char symbol) const
{
    vector<bgf::Move<char>> moves;

    if (n_moves >= 24) return moves;


    for(int x = 0; x < 5; ++x)
    {
        for(int y = 0; y < 5; ++y)
        {
            if (board[x][y] == BLANK) {
                moves.emplace_back(x, y, symbol);
            }
        }
    }
    return moves;
}





// ==================== fiveBYfiveMinimaxPlayer ====================

fiveBYfiveMinimaxPlayer::fiveBYfiveMinimaxPlayer(string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI)
{
}

char fiveBYfiveMinimaxPlayer::opponent_symbol() const
{
    return (symbol == 'X') ? 'O' : 'X';
}

// The whole game has up to 24 moves, so the AI only looks MAX_DEPTH moves ahead.
// The game is won by having MORE three-in-a-row lines at the end, so the score of a
// position is simply: (our lines) - (opponent's lines).
int fiveBYfiveMinimaxPlayer::minimax(fiveBYfiveBoard& sim_board, int depth, bool is_maximizing) const
{
    char mover = is_maximizing ? symbol : opponent_symbol();
    vector<bgf::Move<char>> moves = sim_board.get_valid_moves(mover);

    // Stop when the game is over (no moves left) or when we looked far enough ahead
    if (moves.empty() || depth == MAX_DEPTH)
        return sim_board.count_three_in_a_row(symbol) - sim_board.count_three_in_a_row(opponent_symbol());

    int best_score = is_maximizing ? numeric_limits<int>::min() : numeric_limits<int>::max();

    for (const auto& next_move : moves)
    {
        sim_board.update_board(next_move);
        int score = minimax(sim_board, depth + 1, !is_maximizing);
        sim_board.undo_move(next_move);

        best_score = is_maximizing ? max(best_score, score) : min(best_score, score);
    }
    return best_score;
}

optional<bgf::Move<char>> fiveBYfiveMinimaxPlayer::choose_move()
{
    const bgf::Board<char>* board = get_board_ptr();
    if (!board) return nullopt;

    // We need count_three_in_a_row(), which only fiveBYfiveBoard has, so we make our
    // copy of the board with that exact type (the board we are given IS a fiveBYfiveBoard)
    fiveBYfiveBoard sim_board = *static_cast<const fiveBYfiveBoard*>(board);

    vector<bgf::Move<char>> candidates = sim_board.get_valid_moves(symbol);
    if (candidates.empty()) return nullopt;

    int best_score = numeric_limits<int>::min();
    vector<bgf::Move<char>> best_moves;

    for (const auto& candidate : candidates)
    {
        sim_board.update_board(candidate);
        int score = minimax(sim_board, 1, false);  // after our move it is the opponent's turn
        sim_board.undo_move(candidate);

        if (score > best_score)
        {
            best_score = score;
            best_moves.clear();
        }
        if (score == best_score)
            best_moves.push_back(candidate);
    }

    // Many moves can have the same score, so pick one of the best at random
    uniform_int_distribution<int> dist(0, static_cast<int>(best_moves.size()) - 1);
    return best_moves[dist(rng)];
}


// ==================== fiveBYfiveUI ====================



fiveBYfiveUI::fiveBYfiveUI()
    : bgf::ConsoleUI<char>(5) {}


array<shared_ptr<bgf::Player<char>>, 2> fiveBYfiveUI::setup_players()
{
    auto create_player = [this](const string& label, char symbol) -> shared_ptr<bgf::Player<char>> {
        string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::AI) {
            return make_shared<fiveBYfiveMinimaxPlayer>(name, symbol);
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


optional<bgf::Move<char>> fiveBYfiveUI::get_human_move(const bgf::Player<char>& player)
{
    int x, y;
    cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 4): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 4 || y < 0 || y > 4) {
        cin.clear();
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        cout << "Invalid input. Please enter two numbers between 0 and 4: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());

}
