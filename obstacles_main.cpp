#include "BoardGame_Framework.h"
#include"obstacles_tic_tac_toe.h"


int main(){


    auto ui = std::make_shared<Obstacles_ConsoleUI>();
    auto board = std::make_shared<Obstacles_Board>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
return 0;
}
