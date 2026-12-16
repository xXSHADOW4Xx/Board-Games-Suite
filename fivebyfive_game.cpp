#include"fivebyfive_game.h"
#include <algorithm>



fivebyfiveBoard::fivebyfiveBoard()
    : bgf::Board<char>(5, 5, Empty) {
}
bool fivebyfiveBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();
    if (n_moves >= total_moves) {
        return false; 
    }
    if (!in_bounds(x, y) || board[x][y] != Empty) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}
int fivebyfiveBoard::count_sequences(char symbol) const {
    
    const int d[4][2] = { {0, 1}, {1, 0}, {1, 1}, {1, -1} };
    int count = 0;
    for(int i =0;i<rows;i++){
        for(int j=0; j<columns; j++){
            if(board[i][j]==symbol){
                for(int k=0;k<4;k++){
                    
                    int dx = d[k][0];
                    int dy = d[k][1];
                    int seq_len = 1;
                    int x = i + dx;
                    int y = j + dy;
                    while(in_bounds(x,y) && board[x][y]==symbol){
                        seq_len++;
                        x += dx;
                        y += dy;
                    }
                    if(seq_len>=3){
                        count++;
                    }
                }
            }

        }
    }

    return count;
    

}

bool fivebyfiveBoard::is_win(const bgf::Player<char>& player) const {
    char symbol = player.get_symbol();
    char other_symbol = (symbol == 'X') ? 'O' : 'X';
    if (n_moves ==total_moves && count_sequences(symbol) >count_sequences(other_symbol) ) {
        return true;
    }
    else 
        return false;
    }

bool fivebyfiveBoard::is_lose(const bgf::Player<char>& player) const {
    char symbol = player.get_symbol();
    char other_symbol = (symbol == 'X') ? 'O' : 'X';
    if (n_moves ==total_moves && count_sequences(symbol) <count_sequences(other_symbol) ) {
        return true;
    }
    else 
        return false;
    }
    bool fivebyfiveBoard::is_draw(const bgf::Player<char>& player) const {
    char symbol = player.get_symbol();
    char other_symbol = (symbol == 'X') ? 'O' : 'X';
    if (n_moves ==total_moves && count_sequences(symbol) == count_sequences(other_symbol) ) {
        return true;
    }
    else 
        return false;
    }
    std::vector<bgf::Move<char>> fivebyfiveBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    if (n_moves == total_moves) {
        return {}; 
    }

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == Empty) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}
FiveByFiveSmartPlayer::FiveByFiveSmartPlayer(std::string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {
}

std::optional<bgf::Move<char>> FiveByFiveSmartPlayer::choose_move() {
    const fivebyfiveBoard* board = static_cast<const fivebyfiveBoard*>(boardPtr);
    char other = (symbol == 'X') ? 'O' : 'X';

    std::vector<bgf::Move<char>> moves = board->get_valid_moves(symbol);
    if (moves.empty()) return std::nullopt;

    // shuffle so equal moves are chosen randomly
    std::shuffle(moves.begin(), moves.end(), rng);

    bgf::Move<char> best_move = moves[0];
    int best_score = -1;

    for (const auto& move : moves) {
        // 1) how many sequences do I gain if I play here?
        fivebyfiveBoard mine = *board;   // copy of the board
        mine.update_board(move);
        int attack = mine.count_sequences(symbol) - board->count_sequences(symbol);

        // 2) how many would the opponent gain if he played here?
        fivebyfiveBoard theirs = *board;
        theirs.update_board(bgf::Move<char>(move.get_x(), move.get_y(), other));
        int block = theirs.count_sequences(other) - board->count_sequences(other);

        int score = attack + block;
        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }
    return best_move;
}

fivebyfiveConsoleUI::fivebyfiveConsoleUI()
    : bgf::ConsoleUI<char>(5) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> fivebyfiveConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::AI:
            return std::make_shared<FiveByFiveSmartPlayer>(name, symbol);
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

std::optional<bgf::Move<char>> fivebyfiveConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 4): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 4 || y < 0 || y > 4) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 4: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}