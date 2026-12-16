#include "pyramid.h"
#include <iostream>
#include <limits>


Pyramid_Board::Pyramid_Board()
    : bgf::Board<char>(3, 5, Obstacle) {
        form_pyramid();
}

void Pyramid_Board::form_pyramid(){
    for (int i=0;i<3;i++){
        int j=2;
        for (int k=j-i;k<=j+i;k++){
            board[i][k]=BLANK;
        }

    }
}

bool Pyramid_Board::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }
    

    board[x][y] = sym;
    n_moves++;
    
    return true;
}

bool Pyramid_Board::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    int dx[4]={0,1,1,1};
    int dy[4]={1,0,1,-1};
     
    for (int rows=0;rows<3;rows++){
        for (int cols=0;cols<5;cols++){
            if (board[rows][cols]!=s) continue;

            for (int d=0;d<4;d++){
                int count=1;
                for(int steps=1;steps<3;steps++){
                    int nrows=rows+dx[d]*steps;
                    int ncols=cols+dy[d]*steps;
                    if (!in_bounds(nrows,ncols) || board[nrows][ncols]!=s)
                    break;
                    else count++;

                }
                if (count==3) return true;
            }
            
        }

    }
    return false;
}

bool Pyramid_Board::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}

std::vector<bgf::Move<char>> Pyramid_Board::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(9 - n_moves);

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

Pyramid_ConsoleUI::Pyramid_ConsoleUI(): bgf::ConsoleUI<char>() {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> Pyramid_ConsoleUI::setup_players() {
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

std::optional<bgf::Move<char>> Pyramid_ConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x (0 to 2) and y (0 to 4): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 4) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 4: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}