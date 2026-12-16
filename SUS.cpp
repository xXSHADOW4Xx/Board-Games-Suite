#include "SUS.h"
#include <algorithm>
#include <utility>
#include <limits>
#include <iostream>
using namespace std;

// ==================== SUSBoard ====================

SUSBoard::SUSBoard() : bgf::Board<char> (3, 3, CellBoard)
{
    for (int r = 0; r < rows; ++r)
    {
        for (int c = 0; c < columns; ++c)
        {
            board[r][c] = CellBoard;
        }
    }
}

bool SUSBoard::update_board(const bgf::Move<char>& move)
{
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();
    char upper_sym = static_cast<char>(toupper(static_cast<unsigned char>(sym)));

    if (!in_bounds(x, y) || board[x][y] != CellBoard || (upper_sym != 'S' && upper_sym != 'U'))
    {
        cout << "[rejected] x=" << x << " y=" << y << " sym=" << upper_sym
         << " cell=" << static_cast<int>(board[x][y]) << "\n";
        return false;
    }

    int before = count_sus_sequences();
    board[x][y] = upper_sym;
    int after = count_sus_sequences();
    int points = after - before;

    if(n_moves % 2 == 0)
    {
        P1score += points;
    }
    else
    {
        P2score += points;
    }

    ++n_moves;

return true;
}

int SUSBoard::count_sus_sequences() const
{
    int NumOfSUS = 0;

    for (int i = 0 ; i < 3 ; ++i)
    {
        if (board[0][i] == 'S' && board[1][i] == 'U' && board[2][i] == 'S')
        {
            ++NumOfSUS; 
        }
        if (board[i][0] == 'S' && board[i][1] == 'U' && board[i][2] == 'S')
        {
            ++NumOfSUS;
        }
    }
    if (board[0][0] == 'S' && board[1][1] == 'U' && board[2][2] == 'S')
    {
        ++NumOfSUS;
    }
    if (board[0][2] == 'S' && board[1][1] == 'U' && board[2][0] == 'S')
    {
        ++NumOfSUS;
    }

return NumOfSUS;
}

bool SUSBoard::undo_move(const bgf::Move<char>& move)
{
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == CellBoard) {
        return false;
    }

    int before = count_sus_sequences();
    board[x][y] = CellBoard;
    int after = count_sus_sequences();
    int lostPoints = before - after;

    --n_moves;
    if(n_moves % 2 == 0)
    {
        P1score -= lostPoints;
    }
    else
    {
        P2score -= lostPoints;
    }

return true;
}

bool SUSBoard::is_full() const
{
    return n_moves >= rows*columns;
}

bool SUSBoard::is_win(const bgf::Player<char>& player) const
{
    char Psym = player.get_symbol();
    int scores[2] = {P1score, P2score};
    int idx = Psym-49;

    if (idx != 0 && idx != 1)
    {
        return false;
    }

return is_full() && scores[idx] > scores[1-idx];
}

bool SUSBoard::is_draw(const bgf::Player<char>& player) const
{
    return is_full() && P1score == P2score;
}

unique_ptr<bgf::Board<char>> SUSBoard::clone() const
{
    return make_unique<SUSBoard>(*this);
}

vector<bgf::Move<char>> SUSBoard::get_valid_moves(char symbol) const
{
    vector<bgf::Move<char>> moves;
    moves.reserve((rows*columns) - n_moves);

    for (int i = 0; i < rows ;++i)
    {
        for (int j = 0; j < columns ;++j)
        {
            if (board[i][j] == CellBoard)
            {
                moves.emplace_back(i, j, symbol);
            }
        }
    }

return moves;
}

// ==================== SUSPlayer ====================

SUSPlayer::SUSPlayer(string name, char symbol) : bgf::Player<char>(move(name), symbol, bgf::PlayerType::AI) {};

SUSRandomPlayer::SUSRandomPlayer(string name, char symbol) : bgf::Player<char>(name, symbol, bgf::PlayerType::RANDOM) {}; 

int SUSPlayer::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const
{
    SUSBoard& board = dynamic_cast<SUSBoard&>(sim_board);

    if (board.get_n_moves() >= board.get_rows() * board.get_columns())
    {
        return evaluate_board(*this, board);
    }

    vector<bgf::Move<char>> moves = board.get_valid_moves('S');
    vector<bgf::Move<char>> u_moves = board.get_valid_moves('U');
    moves.insert(moves.end(), u_moves.begin(), u_moves.end());

    if (moves.empty())
    {
        return evaluate_board(*this, board);
    }

    if (is_maximizing)
    {
        int best = numeric_limits<int>::min();

        for (const auto& move : moves)
        {
            if (!board.update_board(move))
            {
                continue;
            }

            int score = minimax(board, depth + 1, false);
            board.undo_move(move);

            best = max(best, score);
        }

        return best;
    }
    else
    {
        int best = numeric_limits<int>::max();

        for (const auto& move : moves)
        {
            if (!board.update_board(move))
            {
                continue;
            }

            int score = minimax(board, depth + 1, true);
            board.undo_move(move);

            best = min(best, score);
        
        return best;
        }
    }
}

int SUSPlayer::evaluate_board(const bgf::Player<char>& player, const SUSBoard& board) const
{
    return player.get_symbol() == '1'? board.P1score - board.P2score : board.P2score - board.P1score;
}

optional<bgf::Move<char>> SUSPlayer::choose_move()
{
    const bgf::Board<char>* current_board = get_board_ptr();
    if (!current_board)
    {
        return nullopt;
    }

    auto sim_board_ptr = current_board->clone();
    SUSBoard& board = dynamic_cast<SUSBoard&>(*sim_board_ptr);

    vector<bgf::Move<char>> moves = board.get_valid_moves('S');
    vector<bgf::Move<char>> u_moves = board.get_valid_moves('U');
    moves.insert(moves.end(), u_moves.begin(), u_moves.end());

    if (moves.empty())
    {
        return nullopt;
    }

    int best_score = numeric_limits<int>::min();
    optional<bgf::Move<char>> best_move = moves.front();

    for (const auto& move : moves)
    {
        if (!board.update_board(move))
        {
            continue;
        }

        int score = minimax(board, 0, false);
        board.undo_move(move);

        if (score > best_score)
        {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}

optional<bgf::Move<char>> SUSRandomPlayer::choose_move()
{
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    std::vector<bgf::Move<char>> moves = board->get_valid_moves(this->symbol);
    if (moves.empty()) return std::nullopt;

    static std::mt19937 rng{ std::random_device{}() };
    std::uniform_int_distribution<int> move_dist(0, static_cast<int>(moves.size()) - 1);
    std::uniform_int_distribution<int> sym_dist(0, 1);

    const bgf::Move<char>& chosen = moves[move_dist(rng)];
    char sym = (sym_dist(rng) == 0) ? 'S' : 'U';

    return bgf::Move<char>(chosen.get_x(), chosen.get_y(), sym);
}

// ==================== SUSConsoleUI ====================

SUSConsoleUI::SUSConsoleUI() : bgf::ConsoleUI<char>(3) {};

array<shared_ptr<bgf::Player<char>>, 2> SUSConsoleUI::setup_players()
{
    auto create_player = [this](const string& label, char symbol) -> shared_ptr<bgf::Player<char>>
    {
        string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type)
        {
        case bgf::PlayerType::RANDOM:
            return make_shared<SUSRandomPlayer>(name, symbol);

        case bgf::PlayerType::AI:
            return make_shared<SUSPlayer>(name, symbol);

        case bgf::PlayerType::HUMAN:
            return make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return
    {
        create_player("Player 1", '1'),
        create_player("Player 2", '2')
    };
}

optional<bgf::Move<char>> SUSConsoleUI::get_human_move(const bgf::Player<char>& player)
{
    char sym;
    int x, y;

    while (true)
    {
        cout << "\n" << player.get_name()
             << " (" << player.get_symbol()
             << "), enter row (0-2), col (0-2), and symbol (S or U): ";

        if (!(cin >> x >> y >> sym))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter two numbers and S or U.\n";
            continue;
        }

        char upper_sym = static_cast<char>(toupper(static_cast<unsigned char>(sym)));

        if (x < 0 || x > 2 || y < 0 || y > 2 || (upper_sym != 'S' && upper_sym != 'U'))
        {
            cout << "Out of range or invalid symbol. Use x, y in [0..2] and symbol S or U.\n";
            continue;
        }

        return bgf::Move<char>(x, y, upper_sym);
    }
    
}