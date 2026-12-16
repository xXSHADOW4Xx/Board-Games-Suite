#include "BoardGame_Framework.h"
#include"pyramid.h"


int main(){


    auto ui = std::make_shared<Pyramid_ConsoleUI>();
    auto board = std::make_shared<Pyramid_Board>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
return 0;
}