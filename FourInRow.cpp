#include "FourInRow.h"
#include <algorithm>
#include <utility>
#include <limits>
#include <optional>
#include <array>
#include <iostream>
using namespace std;

// ==================== FourBoard ====================

FourBoard::FourBoard() : bgf::Board<char> (6, 7, CellBoard)
{
    for (int i = 0; i < rows ;++i)
    {
        for (int j = 0; j < columns ;++j)
        {
            board[i][j] = CellBoard;
        }
    }
}

bool FourBoard::update_board(const bgf::Move<char>& move)
{
    int y = move.get_y();
    char sym = move.get_symbol();

    int target_row = lowest_empty_row(y);
    if (target_row == -1)
    {
        return false;
    }

    board[target_row][y] = sym;
    ++n_moves;

return true;
}

int FourBoard::lowest_empty_row(int col) const
{
    if (col < 0 || col >= columns)
    {
        return -1;
    }

    for (int r = 5; r >= 0 ;--r)
    {
        if (board[r][col] == CellBoard)
        {
            return r;
        }
    }

return -1;
}

bool FourBoard::undo_move(const bgf::Move<char>& move)
{
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == CellBoard)
    {
        return false;
    }

    board[x][y] = CellBoard;
    if (n_moves > 0)
    {
        --n_moves;
    }

return true;
}

bool FourBoard::has_four_from(const char sym) const
{
    for (int row = 0; row < rows ;++row)
    {
        int h_count = 0;
        for (int column = 0; column < columns ;++column)
        {
            if (board[row][column] == sym)
            {
                ++h_count;
            }
            else
            {
                h_count = 0;
            }
            if (h_count == 4)
            {
                return true;
            }
        }
    }

    for (int column = 0; column < columns ;++column)
    {
        int v_count = 0;
        for (int row = 0; row < rows ;++row)
        {
            if (board[row][column] == sym)
            {
                ++v_count;
            }
            else
            {
                v_count = 0;
            }
            if (v_count == 4)
            {
                return true;
            }
        }
    }

    for (int i = 0; i <= 2 ;++i)
    {
        for (int j = 0; j <= 3 ;++j)
        {
            if (board[i][j] == sym && board[i+1][j+1] == sym && board[i+2][j+2] == sym && board[i+3][j+3] == sym)
            {
                return true;
            }
        }
    }

    for (int i = 0; i <= 2 ;++i)
    {
        for (int j = 6; j >= 3 ;--j)
        {
            if (board[i][j] == sym && board[i+1][j-1] == sym && board[i+2][j-2] == sym && board[i+3][j-3] == sym)
            {
                return true;
            }
        }
    }

return false;
}

bool FourBoard::is_win(const bgf::Player<char>& player) const
{
    const char sym = player.get_symbol();

return has_four_from(sym);
}

bool FourBoard::is_full() const
{
    return n_moves >= rows*columns;
}

bool FourBoard::is_draw(const bgf::Player<char>& player) const
{
    char other_sym = (player.get_symbol() == 'X') ? 'O' : 'X';

return is_full() && !is_win(player) && !has_four_from(other_sym);
}

unique_ptr<bgf::Board<char>> FourBoard::clone() const
{
    return make_unique<FourBoard>(*this);
}

vector<bgf::Move<char>> FourBoard::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;
    moves.reserve(columns);

    for (int column = 0; column < columns; ++column)
    {
        int row = lowest_empty_row(column);
        if (row != -1)
        {
            moves.emplace_back(row, column, symbol);
        }
    }

return moves;
}

// ==================== SUSPlayer ====================

FourPlayer::FourPlayer(string name, char symbol) : bgf::Player<char>(move(name), symbol, bgf::PlayerType::AI) {};

int FourPlayer::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const
{
    auto& board = dynamic_cast<FourBoard&>(sim_board);

    char ai_sym = this->get_symbol();
    char empty_sym = ' ';
    char opp_sym = (ai_sym == 'X') ? 'O' : 'X';

    const auto& grid = board.get_board_matrix();
    for (int r = 0; r < board.get_rows(); ++r)
    {
        for (int c = 0; c < board.get_columns(); ++c)
        {
            if (grid[r][c] != empty_sym && grid[r][c] != ai_sym)
            {
                opp_sym = grid[r][c];
                break;
            }
        }
    }

    if (board.has_four_from(ai_sym))
    {
        return 1000000 + depth;
    }
    if (board.has_four_from(opp_sym))
    {
        return -1000000 - depth;
    }    
    if (board.is_full())
    {
        return 0;
    }    
    if (depth == 0)
    {
        return score_position(board, ai_sym, opp_sym, empty_sym);
    }    

    static const int col_order[7] = {3, 2, 4, 1, 5, 0, 6};
    int cols = board.get_columns();

    if (is_maximizing)
    {
        int best_score = std::numeric_limits<int>::min();

        for (int i = 0; i < 7; ++i)
        {
            int col = col_order[i];
            if (col >= cols) continue;

            int row = board.lowest_empty_row(col);
            if (row == -1) continue;

            board.update_board(bgf::Move<char>(row, col, ai_sym));
            int score = minimax(board, depth - 1, false);
            board.update_board(bgf::Move<char>(row, col, empty_sym));

            if (score > best_score)
                best_score = score;
        }
        return best_score;
    }
    else
    {
        int best_score = std::numeric_limits<int>::max();

        for (int i = 0; i < 7; ++i)
        {
            int col = col_order[i];
            if (col >= cols) continue;

            int row = board.lowest_empty_row(col);
            if (row == -1) continue;

            board.update_board(bgf::Move<char>(row, col, opp_sym));
            int score = minimax(board, depth - 1, true);
            board.update_board(bgf::Move<char>(row, col, empty_sym));

            if (score < best_score)
                best_score = score;
        }
        return best_score;
    }
}

int FourPlayer::evaluate_window(const array<char, 4>& window, char ai_sym, char opp_sym, char empty_sym) const
{
    int ai_count = 0;
    int opp_count = 0;
    int empty_count = 0;

    for (int i = 0; i < 4; ++i)
    {
        char cell = window[i];
        if (cell == ai_sym)
        {
            ++ai_count;
        }
        else if (cell == opp_sym)
        {
            ++opp_count;
        }
        else if (cell == empty_sym)
        {
            ++empty_count;
        }
    }

    if (ai_count == 4)
    {
        return 100;
    }
    if (ai_count == 3 && empty_count == 1)
    {
        return 10;
    }
    if (ai_count == 2 && empty_count == 2)
    {
        return 4;
    }
        

    if (opp_count == 3 && empty_count == 1)
    {
        return -12;
    }
    if (opp_count == 2 && empty_count == 2)
    {
        return -4;
    }

return 0;
}

int FourPlayer::score_position(const FourBoard& board_obj, char ai_sym, char opp_sym, char empty_sym) const
{
    const auto& grid = board_obj.get_board_matrix();
    int rows = board_obj.get_rows();
    int cols = board_obj.get_columns();
    int score = 0;

    int center_col = cols / 2;
    int center_count = 0;
    for (int r = 0; r < rows; ++r)
    {
        if (grid[r][center_col] == ai_sym)
        {
            ++center_count;
        }
    }
    score += center_count * 3;

    for (int r = 0; r < rows; ++r)
    {
        for (int c = 0; c <= cols - 4; ++c)
        {
            array<char, 4> window = {grid[r][c], grid[r][c + 1], grid[r][c + 2], grid[r][c + 3]};
            score += evaluate_window(window, ai_sym, opp_sym, empty_sym);
        }
    }

    for (int c = 0; c < cols; ++c)
    {
        for (int r = 0; r <= rows - 4; ++r)
        {
            array<char, 4> window = {grid[r][c], grid[r + 1][c], grid[r + 2][c], grid[r + 3][c]};
            score += evaluate_window(window, ai_sym, opp_sym, empty_sym);
        }
    }

    for (int r = 0; r <= rows - 4; ++r)
    {
        for (int c = 0; c <= cols - 4; ++c)
        {
            array<char, 4> window = {grid[r][c], grid[r + 1][c + 1], grid[r + 2][c + 2], grid[r + 3][c + 3]};
            score += evaluate_window(window, ai_sym, opp_sym, empty_sym);
        }
    }

    for (int r = 0; r <= rows - 4; ++r)
    {
        for (int c = 3; c < cols; ++c)
        {
            array<char, 4> window = {grid[r][c], grid[r + 1][c - 1], grid[r + 2][c - 2], grid[r + 3][c - 3]};
            score += evaluate_window(window, ai_sym, opp_sym, empty_sym);
        }
    }

return score;
}

optional<bgf::Move<char>> FourPlayer::choose_move()
{
    const auto* boardptr = dynamic_cast<const FourBoard*>(this->get_board_ptr());
    if (!boardptr)
    {
        return nullopt;
    }

    char ai_sym = this->get_symbol();
    char empty_sym = ' ';
    char opp_sym = (ai_sym == 'X') ? 'O' : 'X';

    const auto& grid = boardptr->get_board_matrix();
    for (int r = 0; r < boardptr->get_rows(); ++r)
    {
        for (int c = 0; c < boardptr->get_columns(); ++c)
        {
            if (grid[r][c] != empty_sym && grid[r][c] != ai_sym)
            {
                opp_sym = grid[r][c];
                break;
            }
        }
    }

    auto sim = boardptr->clone();
    auto* sim_fb = dynamic_cast<FourBoard*>(sim.get());
    if (!sim_fb)
    {
        return nullopt;
    }

    const int depth = 4;
    static const int col_order[7] = {3, 2, 4, 1, 5, 0, 6};
    int cols = sim_fb->get_columns();

    int best_score = numeric_limits<int>::min();
    int best_row = -1;
    int best_col = -1;

    for (int i = 0; i < 7; ++i)
    {
        int col = col_order[i];
        if (col >= cols) continue;

        int row = sim_fb->lowest_empty_row(col);
        if (row == -1) continue;

        sim_fb->update_board(bgf::Move<char>(row, col, ai_sym));
        int score = minimax(*sim_fb, depth - 1, false);
        sim_fb->update_board(bgf::Move<char>(row, col, empty_sym));

        if (score > best_score || best_col == -1)
        {
            best_score = score;
            best_row = row;
            best_col = col;
        }
    }

    if (best_col == -1)
    {
        return nullopt;
    }

return bgf::Move<char>(best_row, best_col, ai_sym);
}

// ==================== SUSConsoleUI ====================

FourConsoleUI::FourConsoleUI() : bgf::ConsoleUI<char>(3) {};

array<shared_ptr<bgf::Player<char>>, 2> FourConsoleUI::setup_players()
{
    auto create_player = [this](const string& label, char symbol) -> shared_ptr<bgf::Player<char>>
    {
        string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type)
        {
        case bgf::PlayerType::RANDOM:
            return make_shared<bgf::RandomPlayer<char>>(name, symbol);

        case bgf::PlayerType::AI:
            return make_shared<FourPlayer>(name, symbol);

        case bgf::PlayerType::HUMAN:
            return make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return
    {
        create_player("PlayerX", 'X'),
        create_player("PlayerO", 'O')
    };
}

optional<bgf::Move<char>> FourConsoleUI::get_human_move(const bgf::Player<char>& player)
{
    const auto* boardptr = dynamic_cast<const FourBoard*>(player.get_board_ptr());
    int max_col = boardptr ? (boardptr->get_columns() - 1) : 6;

    while (true)
    {
        int y;
        cout << "\n" << player.get_name() << " (" << player.get_symbol()
             << "), enter column (0 to 6): ";

        if (!(cin >> y))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a number between 0 and 6: ";
            continue;
        }

        if (y < 0 || y > max_col)
        {
            cout << "Column out of range. Please enter a number between 0 and 6: ";
            continue;
        }

        if (boardptr)
        {
            int row = boardptr->lowest_empty_row(y);
            if (row == -1)
            {
                cout << "Column " << y << " is full. Choose another column.\n";
                continue;
            }
            return bgf::Move<char>(row, y, player.get_symbol());
        }

        return bgf::Move<char>(0, y, player.get_symbol());
    }
}