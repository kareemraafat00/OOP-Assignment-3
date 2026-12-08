#include "BoardGame_Framework.h"
#include "NumTicTacToe_Game.h"
#include "Infinity_Game.h"
#include <iostream>
#include <limits>
#include <memory>

using namespace std;

// ---------- Game 1: Numerical Tic-Tac-Toe ----------
void play_numerical() {
    auto ui = make_shared<NumUI>();          // console UI of the game
    auto board = make_shared<NumBoard>();    // game rules and board
    auto players = ui->setup_players();      // ask for names and player types

    bgf::GameEngine<int> game(board, players, ui);
    game.run();                              // play until win or draw
}

// ---------- Game 2: Infinity Tic-Tac-Toe ----------
void play_infinity() {
    auto ui = make_shared<InfinityConsoleUI>();
    auto board = make_shared<InfinityBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

// Let the user choose which of the three games to start.
int main() {
    while (true) {
        cout << "\n==============================\n"
             << "   FCAI Board Games Menu\n"
             << "==============================\n"
             << "1. Numerical Tic-Tac-Toe\n"
             << "2. Infinity Tic-Tac-Toe\n"
             << "0. Exit\n"
             << "Choose a game: ";

        int choice;
        // If the user typed something that is not a number, clear and retry
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0) break;

        switch (choice) {
        case 1:
            play_numerical();
            break;
        case 2:
            play_infinity();
            break;
        default:
            cout << "Invalid choice. Try again.\n";
            break;
        }
    }

    cout << "Goodbye!\n";
    return 0;
}
