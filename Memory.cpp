#include "Memory.h"
#include <algorithm>
#include <utility>
#include <limits>
#include <optional>
#include <array>
#include <cstdlib>
#include <iostream>
using namespace std;

// ==================== MemoryBoard ====================

MemoryBoard::MemoryBoard() : bgf::Board<char> (3, 3, CellBoard), MemBoard(3, vector<char>(3, ' '))
{
    for (int row = 0; row < rows ;++row)
    {
        for (int column = 0; column < columns ;++column)
        {
            board[row][column] = CellBoard;
        }
    }
}

bool MemoryBoard::update_board(const bgf::Move<char>& move)
{
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || MemBoard[x][y] != CellBoard)
    {
        return false;
    }

    MemBoard[x][y] = sym;
    board[x][y] = '*';

    ++n_moves;

return true;
}

bool MemoryBoard::has_three_from(const char sym) const
{
    for (int row = 0; row < rows ;++row)
    {
        int count = 0;
        for (int column = 0; column < columns ;++column)
        {
            if (MemBoard[row][column] == sym)
            {
                ++count;
            }
        }
        if (count == 3)
        {
            return true;
        }
    }
    for (int column = 0; column < columns ;++column)
    {
        int count = 0;
        for (int row = 0; row < rows ;++row)
        {
            if (MemBoard[row][column] == sym)
            {
                ++count;
            }
        }
        if (count == 3)
        {
            return true;
        }
    }

return (MemBoard[0][0] == sym && MemBoard[1][1] == sym && MemBoard[2][2] == sym)
                                            || 
       (MemBoard[0][2] == sym && MemBoard[1][1] == sym && MemBoard[2][0] == sym);
}

bool MemoryBoard::is_full() const
{
    return n_moves >= rows * columns;
}

bool MemoryBoard::is_win(const bgf::Player<char>& player) const
{
    const char sym = player.get_symbol();

return has_three_from(sym);
}

bool MemoryBoard::is_draw(const bgf::Player<char>& player) const
{
    char other_sym = (player.get_symbol() == 'X') ? 'O' : 'X';
    
return is_full() && !is_win(player) && !has_three_from(other_sym);
}

// ==================== MemoryPlayer ====================

MemoryRandomPlayer::MemoryRandomPlayer(string name, char symbol) : bgf::Player<char>(name, symbol, bgf::PlayerType::RANDOM) {};

optional<bgf::Move<char>> MemoryRandomPlayer::choose_move()
{
    const auto* boardptr = dynamic_cast<const MemoryBoard*>(this->get_board_ptr());
    if (!boardptr)
        return nullopt;

    const auto& grid = boardptr->get_board_matrix();
    int rows = boardptr->get_rows();
    int cols = boardptr->get_columns();

    vector<pair<int, int>> empty_cells;
    for (int r = 0; r < rows; ++r)
    {
        for (int c = 0; c < cols; ++c)
        {
            if (grid[r][c] == ' ')
            {
                empty_cells.push_back({r, c});
            }
        }
    }

    if (empty_cells.empty())
    {
        return nullopt;
    }

    int idx = rand() % empty_cells.size();
    int x = empty_cells[idx].first;
    int y = empty_cells[idx].second;

return bgf::Move<char>(x, y, this->get_symbol());
}

// ==================== MemoryConsoleUI ====================

MemoryConsoleUI::MemoryConsoleUI() : bgf::ConsoleUI<char>(3) {}

array<shared_ptr<bgf::Player<char>>, 2> MemoryConsoleUI::setup_players()
{
    auto create_player = [this](const string& label, char symbol) -> shared_ptr<bgf::Player<char>>
    {
        string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type)
        {
            case bgf::PlayerType::RANDOM:
                return make_shared<MemoryRandomPlayer>(name, symbol);
            case bgf::PlayerType::HUMAN:
            default:
                return make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return
    {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

optional<bgf::Move<char>> MemoryConsoleUI::get_human_move(const bgf::Player<char>& player)
{
    int x, y;
    cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 2): ";

    while (!(cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2)
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

return bgf::Move<char>(x, y, player.get_symbol());
}