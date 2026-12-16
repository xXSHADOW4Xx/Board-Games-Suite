#include "BoardGame_Framework.h"
#include "SUS.h"
#include "FourInRow.h"
#include "fivebyfive_game.h"
#include "word_game.h"
#include "Misere_Game.h"
#include "Diamond_Game.h"
#include "FourbyFour.h"
#include "pyramid.h"
#include "obstacles_tic_tac_toe.h"
#include "Numerical.h"
#include "Memory.h"
#include <iostream>
using namespace std;

void play_SUS();
void play_FourInRow();
void play_5x5TicTacToe();
void play_Word();
void play_Misere();
void play_Diamond();
void play_4x4TicTacToe();
void play_Pyramid();
void play_Numerical();
void play_Obstacles();
void play_Memory();

int main()
{
    while (true)
    {
        cout << "\n===============================\n"
             << "        NetRunners Menu\n"
             << "===============================\n"
             << "1. SUS\n"
             << "2. Four in a row\n"
             << "3. 5 x 5 Tic Tac Toe\n"
             << "4. Word\n"
             << "5. Misère\n"
             << "6. Diamond\n"
             << "7. 4 x 4 Tic-Tac-Toe\n"
             << "8. Pyramid\n"
             << "9.  Numerical\n"
             << "10. Obstacles\n"
             << "11. Memory\n"
             << "0.  Exit\n"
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
                play_SUS();
                break;
            case 2:
                play_FourInRow();
                break;
            case 3:
                play_5x5TicTacToe();
                break;
            case 4:
                play_Word();
                break;
            case 5:
                play_Misere();
                break;
            case 6:
                play_Diamond();
                break;
            case 7:
                play_4x4TicTacToe();
                break;
            case 8:
                play_Pyramid();
                break;
            case 9:
                play_Numerical();
                break;
            case 10:
                play_Obstacles();
                break;
            case 11:
                play_Memory();
                break;
            default:
                cout << "Invalid choice. Try again.\n";
                break;
        }
    }

return 0;
}


void play_SUS()
{
    auto ui = make_shared<SUSConsoleUI>();
    auto board = make_shared<SUSBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_FourInRow()
{
    auto ui = make_shared<FourConsoleUI>();
    auto board = make_shared<FourBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_5x5TicTacToe()
{
    auto ui = make_shared<fivebyfiveConsoleUI>();
    auto board = make_shared<fivebyfiveBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}


void play_Word()
{
    auto ui = make_shared<WordConsoleUI>();
    auto board = make_shared<Word>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}


void play_Misere()
{
    auto ui = make_shared<MisereConsoleUI>();
    auto board = make_shared<MisereBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}


void play_Diamond()
{
    auto ui = make_shared<DiamondConsoleUI>();
    auto board = make_shared<DiamondBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}


void play_4x4TicTacToe()
{
    auto ui = std::make_shared<FourbyFour_ConsoleUI>();
    auto board = std::make_shared<FourbyFour_Board>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}


void play_Pyramid()
{
    auto ui = std::make_shared<Pyramid_ConsoleUI>();
    auto board = std::make_shared<Pyramid_Board>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_Numerical()
{
    auto ui = make_shared<NumericalConsoleUI>();
    auto board = make_shared<Numerical>();
    auto players = ui->setup_players();
    
    bgf::GameEngine<int> game(board, players, ui);
    game.run();
}

void play_Obstacles()
{
    auto ui = make_shared<Obstacles_ConsoleUI>();
    auto board = make_shared<Obstacles_Board>();
    auto players = ui->setup_players();
    
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_Memory()
{
    auto ui = make_shared<MemoryConsoleUI>();
    auto board = make_shared<MemoryBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}