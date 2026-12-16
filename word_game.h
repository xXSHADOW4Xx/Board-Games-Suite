#pragma once

#include<iostream>
#include<fstream>
#include<memory>
#include<random>
#include<string>
#include<array>
#include"BoardGame_Framework.h"
#include <unordered_set>




class Word : public bgf::Board<char> {
private:
    static constexpr char Empty = ' ';
    static constexpr int  total_moves = 9;
    
    std::unordered_set<std::string> words ;
public:
    
    Word();
    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};
class WordSmartPlayer : public bgf::Player<char> {
private:
    std::mt19937 rng{ std::random_device{}() };

public:
    WordSmartPlayer(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};

class WordConsoleUI : public bgf::ConsoleUI<char>{
public:
    WordConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>,2>setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>&player) override;
};