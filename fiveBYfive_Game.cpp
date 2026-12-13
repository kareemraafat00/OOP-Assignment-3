#include "fiveBYfive_Game.h"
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





// ==================== fiveBYfiveBoard ====================



fiveBYfiveUI::fiveBYfiveUI()
    : bgf::ConsoleUI<char>(5) {}


array<shared_ptr<bgf::Player<char>>, 2> fiveBYfiveUI::setup_players()
{
    auto create_player = [this](const string& label, char symbol) -> shared_ptr<bgf::Player<char>> {
        string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::AI) {
            display_message("Smart AI is not enabled for this game; using Random Computer.");
            type = bgf::PlayerType::RANDOM;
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
