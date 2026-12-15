#pragma once
#include"BoardGame_Framework.h"
#include<vector>
#include<string>
#include <optional>
#include <memory>



class FiveByFiveBoard :public bgf::Board<char> {
private:
    static constexpr char Blank = ' ';
public:
    int count(char symbol)const;
    FiveByFiveBoard();
    bool update_board(const bgf::Move<char>& move) override;
    bool is_draw(const bgf::Player<char>& player) const override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    std::vector<std::vector<char>> get_display_matrix() const override;
    bool undo_move(const bgf::Move<char>& move) override;
    std::unique_ptr<Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};
class FiveByFiveConsoleUI :public bgf::ConsoleUI<char> {
public:
    FiveByFiveConsoleUI();
    void display_board_matrix(const std::vector<std::vector<char>>& matrix) const override;
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
class FiveByFiveAIPlayer :public bgf::Player<char> {
public:
    FiveByFiveAIPlayer(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};