#include "obstacles_tic_tac_toe.h"
#include <iostream>
#include <limits>


Obstacles_Board::Obstacles_Board()
    : bgf::Board<char>(6, 6, BLANK) {
}
void Obstacles_Board::add_obstacle(){
    std::uniform_int_distribution<int> dist(0, 5);

    int count=0;
    while (count<2){
        int x=dist(rng);
        int y=dist(rng);
        if ( board[x][y] == BLANK && n_moves<36){
            board[x][y]='#';
            count++;
            n_moves++;
        }
    }
}

// void Obstacles_Board::add_obstacle() {
//     std::vector<std::pair<int,int>> empty;
//     for (int i = 0; i < rows; ++i)
//         for (int j = 0; j < columns; ++j)
//             if (board[i][j] == BLANK)
//                 empty.emplace_back(i, j);

//     for (int k = 0; k < 2 && !empty.empty(); ++k) {
//         std::uniform_int_distribution<int> dist(0, (int)empty.size() - 1);
//         int idx = dist(rng);

//         board[empty[idx].first][empty[idx].second] = Obstacle;
//         empty.erase(empty.begin() + idx);  
//         ++n_moves;
//     }
// }


bool Obstacles_Board::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }
    

    board[x][y] = sym;
    n_moves++;
    if (n_moves%2==0) {
        add_obstacle();
    }
    return true;
}

bool Obstacles_Board::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    for (int i = 0; i < 6; i++) {
        for (int j=0;j<3;j++){

            if (board[i][j] == s && board[i][j+1] == s && board[i][j+2] == s && board[i][j+3]==s)
              return true;
        }
    }

    for (int i = 0; i < 3; i++) {
        for (int j=0;j<6;j++){

            if (board[i][j] == s && board[i+1][j] == s && board[i+2][j] == s && board[i+3][j]==s)
              return true;
        }
    }

    for (int i = 0; i < 3; i++) {
        for (int j=0;j<3;j++){

            if (board[i][j] == s && board[i+1][j+1] == s && board[i+2][j+2] == s && board[i+3][j+3]==s)
              return true;
        }
    }

    for (int i = 0; i < 3; i++) {
        for (int j=6;j>3;j--){

            if (board[i][j-1] == s && board[i+1][j-2] == s && board[i+2][j-3] == s && board[i+3][j-4]==s)
              return true;
        }
    }
    return false;
}

bool Obstacles_Board::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 36 && !is_win(player);
}

std::vector<bgf::Move<char>> Obstacles_Board::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(36 - n_moves);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

Obstacles_ConsoleUI::Obstacles_ConsoleUI()
    : bgf::ConsoleUI<char>() {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> Obstacles_ConsoleUI::setup_players() {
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

std::optional<bgf::Move<char>> Obstacles_ConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 5): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 5 || y < 0 || y > 5) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 5: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}