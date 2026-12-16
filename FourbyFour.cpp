#include "FourbyFour.h"
#include <iostream>
#include <limits>
#include <cmath>


FourbyFour_Board::FourbyFour_Board()
    : bgf::Board<char>(4,4, BLANK) {

        board[0][0]='O';
        board[0][1]='X';
        board[0][2]='O';
        board[0][3]='X';
        
        board[3][0]='X';
        board[3][1]='O';
        board[3][2]='X';
        board[3][3]='O';
        
}

bool FourbyFour_Board::update_board(const bgf::Move<char>& move) {
    int from_x = move.get_x()/5;
    int from_y = move.get_y()/5;
    int to_x=move.get_x()%5;
    int to_y=move.get_y()%5;

    char sym = move.get_symbol();

    if (!in_bounds(from_x,from_y) || !in_bounds(to_x,to_y) || board[from_x][from_y]!=sym || board[to_x][to_y]!=' ') 
        return false;

    if (std::abs(from_x-to_x) +std::abs(from_y-to_y)!=1)
    return false;

    board[from_x][from_y]=' ';
    board[to_x][to_y]=sym;
    n_moves++;
    return true;

}

bool FourbyFour_Board::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();
    for (int i=0;i<4;i++){
        if((board[i][0]==s && board[i][1]==s &&board[i][2]==s)||
        (board[i][1]==s && board[i][2]==s &&board[i][3]==s))
        return true;
         if((board[0][i]==s && board[1][i]==s &&board[2][i]==s)||
        (board[1][i]==s && board[2][i]==s &&board[3][i]==s))
        return true;
    }
    if (board[0][2]==s && board[1][1]==s &&board[2][0]==s ||
            board[0][3]==s && board[1][2]==s &&board[2][1]==s ||
            board[1][2]==s && board[2][1]==s &&board[3][0]==s ||
            board[1][3]==s && board[2][2]==s &&board[3][1]==s ||
            board[0][1]==s && board[1][2]==s &&board[2][3]==s ||
            board[0][0]==s && board[1][1]==s &&board[2][2]==s ||
            board[1][1]==s && board[2][2]==s &&board[3][3]==s ||
            board[1][0]==s && board[2][1]==s &&board[3][2]==s)
            return true;
    
    return false;
}

bool FourbyFour_Board::is_draw(const bgf::Player<char>& player) const {
    return get_valid_moves(player.get_symbol()).empty() && !is_win(player);
}

std::vector<bgf::Move<char>> FourbyFour_Board::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    int dx[4]={-1,1,0,0};
    int dy[4]={0,0,1,-1};


    for (int i = 0; i < rows; i++) {
        for (int j=0;j<columns;j++){
            if(board[i][j]==symbol){
                for (int d = 0; d < 4; d++) {
                    int nrows=dx[d]+i;
                    int ncols=dy[d]+j;
                    if(in_bounds(nrows,ncols) &&board[nrows][ncols]==BLANK)
                        moves.emplace_back(i*5+nrows,j*5+ncols,symbol);
              
                }
            }
        }
    }
    
    return moves;
}

FourbyFour_ConsoleUI::FourbyFour_ConsoleUI()
    : bgf::ConsoleUI<char>() {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FourbyFour_ConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> FourbyFour_ConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int from_x, from_y,to_x,to_y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter from_x , from_y ,to_x ,to_y (0 to 3): ";

    while (!(std::cin >> from_x >> from_y>>to_x>>to_y) || from_x < 0 || from_x > 3|| to_x > 3 || to_x < 0||
     from_y < 0 || from_y > 3|| to_y > 3 || to_y < 0) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 3: ";
    }
    int changed_x=from_x*5+to_x;
    int changed_y=from_y*5+to_y;

    return bgf::Move<char>(changed_x,changed_y, player.get_symbol());
}