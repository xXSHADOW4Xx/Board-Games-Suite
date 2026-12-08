#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <iomanip>
#include <iostream>
#include <limits>
#include <memory>
#include <optional>
#include <string>
#include <vector>


class Numerical : public bgf::Board<int> {
private:
    bool is_number_used(int number) const;

public:
    static constexpr int Empty = -1;
    static constexpr int player_sum = 15; 

    Numerical();
    bool update_board(const bgf::Move<int>& move) override;
    bool is_win(const bgf::Player<int>& player) const override;
    bool is_draw(const bgf::Player<int>& player) const override;
    std::vector<bgf::Move<int>> get_valid_moves(int symbol) const override;
};
class NumericalConsoleUI : public bgf::ConsoleUI<int> {
public:

    NumericalConsoleUI();
    std::array<std::shared_ptr<bgf::Player<int>>, 2> setup_players() override;
    std::optional<bgf::Move<int>> get_human_move(const bgf::Player<int>& player) override;
     void display_board_matrix(const std::vector<std::vector<int>>& matrix) const override;
};