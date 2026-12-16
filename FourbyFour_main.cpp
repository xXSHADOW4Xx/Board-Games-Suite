#include "BoardGame_Framework.h"
#include"FourbyFour.h"


int main(){


    auto ui = std::make_shared<FourbyFour_ConsoleUI>();
    auto board = std::make_shared<FourbyFour_Board>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
return 0;
}