#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <vector>
#include <optional>
#include <iostream>
using namespace std;

class SUSBoard : public bgf::Board<char>
{
    private:
        char CellBoard = ' ';

        int count_sus_sequences() const;
        bool is_full() const;
    
    public:
        int P1score = 0;
        int P2score = 0;
        
        SUSBoard();

        virtual bool update_board(const bgf::Move<char>& move) override;
        virtual bool is_win(const bgf::Player<char>& player) const override;
        virtual bool is_draw(const bgf::Player<char>& player) const override;

        virtual bool undo_move(const bgf::Move<char>& move) override;
        virtual unique_ptr<bgf::Board<char>> clone() const override;
        virtual vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class SUSPlayer : public bgf::Player<char>
{
    private:
        int minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const;
        int evaluate_board(const bgf::Player<char>& player, const SUSBoard& board) const;

    public:
        SUSPlayer(string name, char symbol);

        optional<bgf::Move<char>> choose_move() override;
};

class SUSRandomPlayer : public bgf::Player<char>
{
    public:
        SUSRandomPlayer(string name, char symbol);

        optional<bgf::Move<char>> choose_move() override;
};

class SUSConsoleUI : public bgf::ConsoleUI<char>
{
    public:
        SUSConsoleUI();

        array<shared_ptr<bgf::Player<char>>, 2> setup_players() override;
        optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};