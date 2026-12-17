#pragma once
 
#include "BoardGame_Framework.h" 
#include <array>
#include <optional>



class Pyramid_Board: public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    static constexpr char Obstacle = '#';
    void form_pyramid();

public:
    Pyramid_Board();

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    bool undo_move(const bgf::Move<char>& move) override;
    std::unique_ptr<bgf::Board<char>> clone() const override;

    
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class Pyramid_AIPlayer : public bgf::Player<char> {
private:
    char opponent_symbol() const;
    int minimax(bgf::Board<char>& b, int depth, int alpha, int beta, bool maximizing) const;

public:
    Pyramid_AIPlayer(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};


class Pyramid_ConsoleUI : public bgf::ConsoleUI<char> {
public:
    Pyramid_ConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};