#include "BoardGame_Framework.h"
#include "Numerical.h"


int main(){
    
    auto ui = std::make_shared<NumericalConsoleUI>();
    auto board = std::make_shared<Numerical>();
    auto players = ui->setup_players();

    bgf::GameEngine<int> game(board, players, ui);
    game.run();

    
    return 0;
    
}
