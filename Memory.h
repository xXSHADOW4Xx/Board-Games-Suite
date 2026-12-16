#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <vector>
#include <optional>
#include <iostream>
using namespace std;

class MemoryBoard : public bgf::Board<char>
{
    private:
        char CellBoard = ' ';
        vector<vector<char>> MemBoard;

    public:
        MemoryBoard();

        bool has_three_from(const char sym) const;
        bool is_full() const;

        virtual bool update_board(const bgf::Move<char>& move) override;
        virtual bool is_win(const bgf::Player<char>& player) const override;
        virtual bool is_draw(const bgf::Player<char>& player) const override;
};

class MemoryRandomPlayer : public bgf::Player<char>
{
    public:
        MemoryRandomPlayer(string name, char symbol);

        optional<bgf::Move<char>> choose_move() override;
};

class MemoryConsoleUI : public bgf::ConsoleUI<char>
{
    public:
        MemoryConsoleUI();

        array<shared_ptr<bgf::Player<char>>, 2> setup_players() override;
        optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};