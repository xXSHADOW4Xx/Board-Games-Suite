#include "word_game.h"


Word::Word()
    :bgf::Board<char>(3,3,Empty)
    {
        std::string line;
        std::ifstream read("dic.txt");
    while(std::getline(read, line)){
        words.insert(line);
        
    }
      
    }

bool Word ::update_board(const bgf::Move<char>& move){
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();
    

    if (n_moves >= total_moves) {
        return false; 
    }
    if (!in_bounds(x, y) || board[x][y] != Empty) {
        return false;
    }

    if(sym>='A'&& sym<='Z'){
        board[x][y] = sym;
    }
    else {
        return false;
    }
    ++n_moves;
    return true;
    }

bool Word:: is_win(const bgf::Player<char>& player)const {
    auto check_win= [this](char a ,char b, char c){
        std::string mot = std::string{a,b,c};
        return a!= Empty && b!=Empty && c!=Empty && words.count(mot)>0;
    };
    for (int i=0; i<3;i++){
        if (check_win(board[i][0],board[i][1],board[i][2])|| check_win(board[0][i],board[1][i],board[2][i]))
            return true;
    }
    return check_win(board[0][0],board[1][1],board[2][2])||check_win(board[0][2],board[1][1],board[2][0]);

}
bool Word:: is_draw(const bgf::Player<char>& player) const{
    return n_moves == 9 && !is_win(player);

}
std::vector<bgf::Move<char>> Word::get_valid_moves(char ) const {
    std::vector<bgf::Move<char>> moves;

    if (n_moves >= total_moves) {
        return moves;                                  
    }

    moves.reserve((total_moves - n_moves) * 26);       

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] != Empty) continue;         

            for (char letter = 'A'; letter <= 'Z'; ++letter) {
                moves.emplace_back(i, j, letter);      
            }
        }
    }
    return moves;
}
bool Word::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == Empty) {
        return false;
    }

    board[x][y] = Empty;
    --n_moves;
    return true;
}

std::unique_ptr<bgf::Board<char>> Word::clone() const {
    return std::make_unique<Word>(*this);
}
WordSmartPlayer::WordSmartPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}
std::optional<bgf::Move<char>> WordSmartPlayer::choose_move() {
    const bgf::Board<char>* board = get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim = board->clone();
    if (!sim) return std::nullopt;

    std::vector<bgf::Move<char>> candidates = sim->get_valid_moves(symbol);
    if (candidates.empty()) return std::nullopt;

    bgf::Player<char> probe("probe", symbol, bgf::PlayerType::AI);


    for (const auto& move : candidates) {
        sim->update_board(move);
        bool wins = sim->is_win(probe);
        sim->undo_move(move);
        if (wins) return move;
    }

  
    std::vector<bgf::Move<char>> safe;
    for (const auto& move : candidates) {
        sim->update_board(move);

        bool is_safe = true;
        for (const auto& reply : sim->get_valid_moves(symbol)) {
            sim->update_board(reply);
            bool opponent_wins = sim->is_win(probe);
            sim->undo_move(reply);
            if (opponent_wins) {
                is_safe = false;
                break;
            }
        }

        sim->undo_move(move);
        if (is_safe) safe.push_back(move);
    }


    const std::vector<bgf::Move<char>>& pool = safe.empty() ? candidates : safe;
    std::uniform_int_distribution<int> dist(0, static_cast<int>(pool.size()) - 1);
    return pool[dist(rng)];
}


WordConsoleUI::WordConsoleUI()
: bgf::ConsoleUI<char>(3) {
}
    std::array<std::shared_ptr<bgf::Player<char>>,2>WordConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::AI:
            return std::make_shared<WordSmartPlayer>(name, symbol);
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };
        return {
        create_player("Player A", 'A'),
        create_player("Player B", 'B')
    };
}


    std::optional<bgf::Move<char>> WordConsoleUI::get_human_move(const bgf::Player<char>&player){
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
    int x      = read_value("Enter row (0-2): ", 0, 2);
    int y      = read_value("Enter column (0-2): ", 0, 2);
    auto check_word =[](const std:: string& question , char a,char b){
        char v;
        std::cout<<question;
        while(!(std::cin >> v) || v<a || v>b ){
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout<<"Invalid input. "<<question;
        }
        return v;
    } ;
    char symbol = check_word("Enter symbol (A-Z): ", 'A', 'Z');

    return bgf::Move<char>(x, y, symbol);
}
   