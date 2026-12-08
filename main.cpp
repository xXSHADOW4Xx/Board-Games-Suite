#include "BoardGame_Framework.h"
#include "obstacles_tic_tac_toe.h"
#include "Numerical.h"
#include <iostream>
using namespace std;

void play_numerical();
void play_obstacles();

int main()
{
    while (true)
    {
        cout << "\n==============================\n"
             << "        Board Games Menu\n"
             << "==============================\n"
             << "1. Numerical\n"
             << "2. Obstacles\n"
             << "0. Exit\n"
             << "Choose a game: ";

        int choice;
        if (!(cin >> choice))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0)
        {
            break;
        }
        
        switch (choice)
        {
            case 1:
                play_numerical();
                break;
            case 2:
                play_obstacles();
                break;
            default:
                cout << "Invalid choice. Try again.\n";
                break;
        }
    }

return 0;
}


void play_numerical()
{
    auto ui = make_shared<NumericalConsoleUI>();
    auto board = make_shared<Numerical>();
    auto players = ui->setup_players();

    bgf::GameEngine<int> game(board, players, ui);
    game.run();
}

void play_obstacles()
{
    auto ui = make_shared<Obstacles_ConsoleUI>();
    auto board = make_shared<Obstacles_Board>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
