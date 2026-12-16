#include "Word_Game.h"
#include <algorithm>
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


bool WordBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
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


unique_ptr<bgf::Board<char>> WordBoard::clone() const {
    return make_unique<WordBoard>(*this);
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


// ==================== WordMinimaxPlayer ====================

WordMinimaxPlayer::WordMinimaxPlayer(string name, char symbol)
    : bgf::Player<char>(move(name), symbol, bgf::PlayerType::AI) {
}


int WordMinimaxPlayer::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const
{
    // If there is a word on the board, the player who moved LAST made it.
    // is_maximizing means it is the AI's turn now, so the last mover was the opponent.
    if (sim_board.is_win(*this)) {
        return is_maximizing ? depth - 10 : 10 - depth;
    }

    // Draw, or we looked far enough ahead: stop and call it neutral
    if (sim_board.is_draw(*this) || depth == MAX_DEPTH) {
        return 0;
    }

    int best_score = is_maximizing ? numeric_limits<int>::min() : numeric_limits<int>::max();

    for (const auto& move : sim_board.get_valid_moves(this->symbol)) {
        sim_board.update_board(move);
        int score = minimax(sim_board, depth + 1, !is_maximizing);
        sim_board.undo_move(move);

        best_score = is_maximizing ? max(best_score, score) : min(best_score, score);
    }
    return best_score;
}


optional<bgf::Move<char>> WordMinimaxPlayer::choose_move()
{
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return nullopt;

    // Work on a copy so the real board is never touched
    unique_ptr<bgf::Board<char>> sim_board = board->clone();
    if (!sim_board) return nullopt;

    vector<bgf::Move<char>> candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) return nullopt;

    int best_score = numeric_limits<int>::min();
    vector<bgf::Move<char>> best_moves;

    for (const auto& move : candidates) {
        sim_board->update_board(move);
        int score = minimax(*sim_board, 1, false);  // after our move it is the opponent's turn
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_moves.clear();
        }
        if (score == best_score) {
            best_moves.push_back(move);
        }
    }

    // Many moves usually have the same score, so pick one of the best at random
    uniform_int_distribution<int> dist(0, static_cast<int>(best_moves.size()) - 1);
    return best_moves[dist(rng)];
}


// ==================== WordUI ====================

WordUI::WordUI()
    : bgf::ConsoleUI<char>(3) {}


array<shared_ptr<bgf::Player<char>>, 2> WordUI::setup_players()
{
    auto create_player = [this](const string& label, char symbol) -> shared_ptr<bgf::Player<char>> {
        string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return make_shared<WordMinimaxPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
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

    letter = static_cast<char>(toupper(static_cast<unsigned char>(letter)));
    return bgf::Move<char>(x, y, letter);
}
