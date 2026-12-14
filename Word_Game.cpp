#include "Word_Game.h"
#include <cctype>
#include <fstream>
#include <iostream>
#include <limits>

// ==================== WordBoard ====================

WordBoard::WordBoard()
    : bgf::Board<char>(3, 3, BLANK) {
    // Read every word from dic.txt into the set
    ifstream file("dic.txt");
    string word;
    while (file >> word) 
    {
        dictionary.insert(word);
    }
}


bool WordBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char letter = move.get_symbol();

    if(!in_bounds(x, y) || board[x][y] != BLANK || !isalpha(letter)) {  
        return false; // Invalid move
    }

    board[x][y] = letter;
    ++n_moves;
    return true;
}



bool WordBoard::is_win(const bgf::Player<char>& player) const 
{

    auto is_valid_word = [this](char a, char b, char c)
    {
        return dictionary.count(string{a, b, c}) > 0; 
    };


    for(int i = 0; i < 3; ++i)
    {
        if(is_valid_word(board[i][0], board[i][1], board[i][2]) ||  // Check rows
           is_valid_word(board[0][i], board[1][i], board[2][i]))    // Check columns
        {
            return true;
        }
    }

    return is_valid_word(board[0][0], board[1][1], board[2][2]) ||  // Check main diagonal
               is_valid_word(board[0][2], board[1][1], board[2][0]);    // Check anti-diagonal
}


bool WordBoard::is_draw(const bgf::Player<char>& player) const
{
    return (n_moves == 9) && !is_win(player);
}



vector<bgf::Move<char>> WordBoard::get_valid_moves(char symbol) const 
{

    vector<bgf::Move<char>> moves;
    moves.reserve((9 - n_moves) * 26);  // MAX possible moves 

    for(int x = 0; x < 3; ++x)
    {
        for(int y = 0; y < 3; ++y)
        {
            if (board[x][y] == BLANK) 
            {
                for(char letter = 'A'; letter <= 'Z'; ++letter)
                {
                    moves.emplace_back(x, y, letter);
                }
            }
        }
    }
    return moves;
}




// ==================== WordUI ====================

    

WordUI::WordUI()
    : bgf::ConsoleUI<char>(3) {}


array<shared_ptr<bgf::Player<char>>, 2> WordUI::setup_players()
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
        create_player("Player 1", '1'),
        create_player("Player 2", '2')
    };
}


optional<bgf::Move<char>> WordUI::get_human_move(const bgf::Player<char>& player)
{
    int x, y;
    char letter;


    cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 2) and an uppercase letter: ";

    while (!(std::cin >> x >> y >> letter) || x < 0 || x > 2 || y < 0 || y > 2 || !isalpha(letter)) 
    {
        cin.clear();
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        cout << "Invalid input. Please enter two numbers between 0 and 2 and an uppercase letter: ";
    }

    return bgf::Move<char>(x, y, letter);
}
