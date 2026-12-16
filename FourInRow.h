#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <vector>
#include <optional>
#include <iostream>
using namespace std;

class FourBoard : public bgf::Board<char>
{
    private:
        char CellBoard = ' ';

    public:
        FourBoard();

        int lowest_empty_row(int col) const;
        bool has_four_from(const char sym) const;
        bool is_full() const;

        virtual bool update_board(const bgf::Move<char>& move) override;
        virtual bool is_win(const bgf::Player<char>& player) const override;
        virtual bool is_draw(const bgf::Player<char>& player) const override;

        virtual bool undo_move(const bgf::Move<char>& move) override;
        virtual unique_ptr<bgf::Board<char>> clone() const override;
        virtual vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class FourPlayer : public bgf::Player<char>
{
    private:
        int minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const;
        int evaluate_window(const array<char, 4>& window, char ai_sym, char opp_sym, char empty_sym) const;
        int score_position(const FourBoard& board_obj, char ai_sym, char opp_sym, char empty_sym) const;

    public:
        FourPlayer(string name, char symbol);

        optional<bgf::Move<char>> choose_move() override;
};

class FourConsoleUI : public bgf::ConsoleUI<char>
{
    public:
        FourConsoleUI();

        array<shared_ptr<bgf::Player<char>>, 2> setup_players() override;
        optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};