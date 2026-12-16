#pragma once
 
#include "BoardGame_Framework.h" 
#include <array>
#include <random>
#include <optional>


class fivebyfiveBoard : public bgf::Board<char> {
private:
    static constexpr char Empty = ' ';
    static constexpr int  total_moves = 24;

public:
     

    fivebyfiveBoard();
    bool update_board(const bgf::Move<char>& move) override;
    int count_sequences(char symbol) const;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};



class FiveByFiveSmartPlayer : public bgf::Player<char> {
private:
    std::mt19937 rng{ std::random_device{}() };

public:
    FiveByFiveSmartPlayer(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};

class fivebyfiveConsoleUI : public bgf::ConsoleUI<char> {
public:
    fivebyfiveConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};