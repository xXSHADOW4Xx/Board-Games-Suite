#include "Diamond_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include <cmath>
DiamondBoard::DiamondBoard()
    : bgf::Board<char>(7, 7, INVALID)
{
    for (int r = 0; r < rows; ++r)
    {
        for (int c = 0; c < columns; ++c)
        {
            if (std::abs(r - 3) + std::abs(c - 3) <= 3)
            {
                board[r][c] = BLANK;
            }
        }
    }
}

bool DiamondBoard::update_board(const bgf::Move<char> &move)
{
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK)
    {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}
bool DiamondBoard::undo_move(const bgf::Move<char> &move)
{
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK)
    {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}
bool DiamondBoard::has_line(char sym, int target_len, int dr, int dc) const
{
    for (int r = 0; r < rows; ++r)
    {
        for (int c = 0; c < columns; ++c)
        {
            if (board[r][c] != sym)
                continue;

            int count = 0;
            int curr_r = r;
            int curr_c = c;

            while (in_bounds(curr_r, curr_c) && board[curr_r][curr_c] == sym)
            {
                ++count;
                if (count == target_len)
                    return true;
                curr_r += dr;
                curr_c += dc;
            }
        }
    }
    return false;
}
bool DiamondBoard::is_win(const bgf::Player<char> &player) const
{
    char s = player.get_symbol();

    const int dirs[4][2] = {
        {0, 1},
        {1, 1},
        {1, 0},
        {1, -1}};

    for (int d1 = 0; d1 < 4; ++d1)
    {
        for (int d2 = 0; d2 < 4; ++d2)
        {
            if (d1 == d2)
                continue;

            bool has_three = has_line(s, 3, dirs[d1][0], dirs[d1][1]);
            bool has_four = has_line(s, 4, dirs[d2][0], dirs[d2][1]);

            if (has_three && has_four)
            {
                return true;
            }
        }
    }

    return false;
}
bool DiamondBoard::is_draw(const bgf::Player<char> &player) const
{
    return n_moves == 25 && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> DiamondBoard::clone() const
{
    return std::make_unique<DiamondBoard>(*this);
}

std::vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;
    moves.reserve(25 - n_moves);

    for (int i = 0; i < rows; ++i)
    {
        for (int j = 0; j < columns; ++j)
        {
            if (board[i][j] == BLANK)
            {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}
DiamondMinimaxPlayer::DiamondMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI)
{
}

char DiamondMinimaxPlayer::opponent_symbol() const
{
    return (this->symbol == 'X') ? 'O' : 'X';
}
int DiamondMinimaxPlayer::evaluate(const bgf::Board<char> &sim_board) const
{
    int score = 0;
    if (sim_board.get_cell(3, 3) == this->symbol)
        score += 5;
    else if (sim_board.get_cell(3, 3) == opponent_symbol())
        score -= 5;
    return score;
}
int DiamondMinimaxPlayer::minimax(bgf::Board<char> &sim_board, int depth, int alpha, int beta, bool is_maximizing) const
{
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_win(self_probe))
        return 100 - depth;
    if (sim_board.is_win(opp_probe))
        return depth - 100;
    if (sim_board.is_draw(self_probe))
        return 0;
    if (depth >= MAX_DEPTH)
        return evaluate(sim_board);
    if (is_maximizing)
    {
        int best_score = std::numeric_limits<int>::min();
        for (const auto &move : sim_board.get_valid_moves(this->symbol))
        {
            sim_board.update_board(move);
            best_score = std::max(best_score, minimax(sim_board, depth + 1, alpha, beta, false));
            sim_board.undo_move(move);
            alpha = std::max(alpha, best_score);
            if (beta <= alpha)
                break;
        }
        return best_score;
    }
    else
    {
        int best_score = std::numeric_limits<int>::max();
        for (const auto &move : sim_board.get_valid_moves(opponent_symbol()))
        {
            sim_board.update_board(move);
            best_score = std::min(best_score, minimax(sim_board, depth + 1, alpha, beta, true));
            sim_board.undo_move(move);
            beta = std::min(beta, best_score);
            if (beta <= alpha)
                break;
        }
        return best_score;
    }
}

std::optional<bgf::Move<char>> DiamondMinimaxPlayer::choose_move()
{
    const bgf::Board<char> *board = this->get_board_ptr();
    if (!board)
        return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim_board = board->clone();
    if (!sim_board)
        return std::nullopt;

    std::vector<bgf::Move<char>> candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty())
        return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = std::nullopt;
    int alpha = std::numeric_limits<int>::min();
    int beta = std::numeric_limits<int>::max();
    for (const auto &move : candidates)
    {
        sim_board->update_board(move);
        int score = minimax(*sim_board, 0, alpha, beta, false);
        sim_board->undo_move(move);

        if (score > best_score)
        {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}
DiamondConsoleUI::DiamondConsoleUI()
    : bgf::ConsoleUI<char>(3)
{
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> DiamondConsoleUI::setup_players()
{
    auto create_player = [this](const std::string &label, char symbol) -> std::shared_ptr<bgf::Player<char>>
    {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type)
        {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<DiamondMinimaxPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')};
}

std::optional<bgf::Move<char>> DiamondConsoleUI::get_human_move(const bgf::Player<char> &player)
{
    int x, y;
    std::cout << "\n"
              << player.get_name() << " (" << player.get_symbol()
              << "), enter x and y (0 to 6): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 6 || y < 0 || y > 6)
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 6: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}