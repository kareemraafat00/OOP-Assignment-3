#include "BoardGame_Framework.h"
#include "Word_Game.h"
#include "diamond_Game.h"
#include "fiveBYfive_Game.h"
#include "FourByFour_Game.h"
#include "FourInARow_Game.h"
#include "Infinity_Game.h"
#include "Memory_Game.h"
#include "misere_game.h"
#include "NumTicTacToe_Game.h"
#include "Pyramid_Game.h"
#include "SUS_Game.h"

#include "Word_Game.cpp"
#include "diamond_Game.cpp"
#include "fiveBYfive_Game.cpp"
#include "FourByFour_Game.cpp"
#include "FourInARow_Game.cpp"
#include "Infinity_Game.cpp"
#include "Memory_Game.cpp"
#include "misere_game.cpp"
#include "NumTicTacToe_Game.cpp"
#include "Pyramid_Game.cpp"
#include "SUS_Game.cpp"

#include <iostream>
#include <limits>
#include <memory>

using namespace std;

template <typename T>
void play(shared_ptr<bgf::Board<T>> board, shared_ptr<bgf::UI<T>> ui)
{
    auto players = ui->setup_players();
    bgf::GameEngine<T> engine(board, players, ui);
    engine.run();
}

void show_menu()
{
    cout << "\n===== Board Games =====\n"
         << " 1. Word Tic-Tac-Toe\n"
         << " 2. Diamond\n"
         << " 3. 5x5 Tic-Tac-Toe\n"
         << " 4. 4x4 Tic-Tac-Toe\n"
         << " 5. Four in a Row\n"
         << " 6. Infinity Tic-Tac-Toe\n"
         << " 7. Memory Tic-Tac-Toe\n"
         << " 8. Misere Tic-Tac-Toe\n"
         << " 9. Numerical Tic-Tac-Toe\n"
         << "10. Pyramid Tic-Tac-Toe\n"
         << "11. SUS\n"
         << " 0. Exit\n"
         << "Choose a game: ";
}

int main()
{
    int choice = -1;

    while (choice != 0)
    {
        show_menu();

        // If the user types something that is not a number, clear the error and ask again
        if (!(cin >> choice))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            choice = -1;
        }

        switch (choice)
        {
        case 1:
            play<char>(make_shared<WordBoard>(), make_shared<WordUI>());
            break;
        case 2:
            play<char>(make_shared<DiamondBoard>(), make_shared<DiamondUI>());
            break;
        case 3:
            play<char>(make_shared<fiveBYfiveBoard>(), make_shared<fiveBYfiveUI>());
            break;
        case 4:
            play<char>(make_shared<FourByFourBoard>(), make_shared<FourByFourConsoleUI>());
            break;
        case 5:
            play<char>(make_shared<FourInARowBoard>(), make_shared<FourInARowConsoleUI>());
            break;
        case 6:
            play<char>(make_shared<InfinityBoard>(), make_shared<InfinityConsoleUI>());
            break;
        case 7:
            play<char>(make_shared<MemoryBoard>(), make_shared<MemoryUI>());
            break;
        case 8:
            play<char>(make_shared<MisereBoard>(), make_shared<MisereUI>());
            break;
        case 9:
            play<int>(make_shared<NumBoard>(), make_shared<NumUI>());
            break;
        case 10:
            play<char>(make_shared<PyramidBoard>(), make_shared<PyramidConsoleUI>());
            break;
        case 11:
        {
            auto board = make_shared<SUSBoard>();
            play<char>(board, make_shared<SUSConsoleUI>(board));
            break;
        }
        case 0:
            cout << "Goodbye!\n";
            break;
        default:
            cout << "Invalid choice, try again.\n";
        }
    }

    return 0;
}