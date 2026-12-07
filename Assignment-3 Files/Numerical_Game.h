#pragma once
#include "BoardGame_Framework.h"
#include <vector>
#include <array>
#include <memory>


class NumericalBoard : public bgf::Board<int>{
private:
    std::vector<bool> exist;
public:
    static constexpr int BLANK = -15;
    NumericalBoard() ;
    bool valid_num(const int& num) const ;
    bool valid_position(const int& x , const int& y) const ;
    bool update_board(const bgf::Move<int> &move) override;
    bool is_draw(const bgf::Player<int> &player) const override;
    bool is_win(const bgf::Player<int> &player) const override;
};

class  numericalConsoleUI : public bgf::ConsoleUI<int>{
    const std::shared_ptr<NumericalBoard> pt ;
public:
    numericalConsoleUI(const std::shared_ptr<NumericalBoard>& p);
    void display_board_matrix(const std::vector<std::vector<int>> &matrix) const override;
    void print_valid_numbers() const;
    std::array<std::shared_ptr<bgf::Player<int>>, 2> setup_players() override;
    std::optional<bgf::Move<int>> get_human_move(const bgf::Player<int>& player) override;
};