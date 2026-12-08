#include "Numerical.h"

Numerical::Numerical()
    : bgf::Board<int>(3, 3, Empty)
{
}

bool Numerical::update_board(const bgf::Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();
    int number = move.get_symbol();
   if (is_number_used(number)) {
        return false;
    }
    if (number < 1 || number > 9) {
        return false;
    }
    if (!in_bounds(x, y) || board[x][y] != Empty) {
        return false;
    }
    if ((number % 2) == (n_moves % 2)) {
        return false;
    }
    
    
    board[x][y] = number;
    ++n_moves;
    return true;
}

bool Numerical::is_number_used(int number) const {
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == number) {
                return true; 
            }
        }
    }
    return false;            
}
bool Numerical::is_win(const bgf::Player<int>&)const {
    
    auto win =[](int a, int b, int c){
        return a!= Empty&& b!=Empty && c!=Empty && a+b+c==player_sum;

    };

    for (int i=0; i<3;i++){
        if (win(board[i][0],board[i][1],board[i][2])|| win(board[0][i],board[1][i],board[2][i]))
            return true;
    }
    return win(board[0][0],board[1][1],board[2][2])||win(board[0][2],board[1][1],board[2][0]);
}
bool Numerical::is_draw(const bgf::Player<int>& player) const {
    return n_moves == 9 && !is_win(player);
}
std::vector<bgf::Move<int>> Numerical::get_valid_moves(int ) const {
    std::vector<bgf::Move<int>> moves;
      for (int num = 1; num <= 9; ++num) {
        if (num % 2 == n_moves % 2 || is_number_used(num))
            continue;

        for (int i = 0; i < rows; ++i)
            for (int j = 0; j < columns; ++j)
                if (board[i][j] == Empty)
                    moves.emplace_back(i, j, num);
    }
    return moves;
}


NumericalConsoleUI::NumericalConsoleUI()
    : bgf::ConsoleUI<int>(3) {
}
std::array<std::shared_ptr<bgf::Player<int>>, 2> NumericalConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, int symbol) -> std::shared_ptr<bgf::Player<int>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<int>>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<int>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };
    return {
        create_player("Player 1 (odd numbers)", 1),
        create_player("Player 2 (even numbers)", 2)
    };
}

std::optional<bgf::Move<int>> NumericalConsoleUI::get_human_move(const bgf::Player<int>& player) {
    auto read_value =[](const std:: string& question , int L,int H){
        int v;
        std::cout<<question;
        while(!(std::cin >> v) || v<L || v>H ){
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout<<"Invalid input. "<<question;
        }
        return v;
    } ;
 const char* kind = (player.get_symbol() == 1) ? "odd" : "even";
    std::cout << "\n" << player.get_name() << "'s turn (use " << kind << " numbers)\n";

    int x      = read_value("Enter row (0-2): ", 0, 2);
    int y      = read_value("Enter column (0-2): ", 0, 2);
    int number = read_value("Enter number (1-9): ", 1, 9);

    return bgf::Move<int>(x, y, number);
}

void NumericalConsoleUI::display_board_matrix(const std::vector<std::vector<int>>& matrix) const {
    if (matrix.empty() || matrix[0].empty()) return;

    int rows = static_cast<int>(matrix.size());
    int cols = static_cast<int>(matrix[0].size());

    std::cout << "\n    ";
    for (int j = 0; j < cols; ++j)
        std::cout << std::setw(cell_width + 1) << j;
    std::cout << "\n   " << std::string((cell_width + 2) * cols, '-') << "\n";

    for (int i = 0; i < rows; ++i) {
        std::cout << std::setw(2) << i << " |";
        for (int j = 0; j < cols; ++j) {
            if (matrix[i][j] == Numerical::Empty)
                std::cout << std::setw(cell_width) << ' ' << " |";   
            else
                std::cout << std::setw(cell_width) << matrix[i][j] << " |";
        }
        std::cout << "\n   " << std::string((cell_width + 2) * cols, '-') << "\n";
    }
    std::cout << std::endl;
}