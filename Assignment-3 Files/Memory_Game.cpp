#include"Memory_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include<vector>
#include<iomanip>
#include<string>

using namespace std;


vector<vector<char>>MemoryBoard::get_display_matrix() const {
    vector<vector<char>>cpy = board;
    for (int i = 0; i < Board::rows; i++) {
        for (int j = 0; j < Board::columns; j++) {
            if (Board::board[i][j] != Blank) {
                cpy[i][j] = '?';
            }
        }
    }
    return cpy;
}

MemoryBoard::MemoryBoard()
    : bgf::Board<char>(3, 3, Blank) {
}

bool MemoryBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != Blank) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool MemoryBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == Blank) {
        return false;
    }

    board[x][y] = Blank;
    --n_moves;
    return true;
}

bool MemoryBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    for (int i = 0; i < 3; ++i) {
        if ((board[i][0] == s && board[i][1] == s && board[i][2] == s) ||
            (board[0][i] == s && board[1][i] == s && board[2][i] == s)) {
            return true;
        }
    }

    return (board[0][0] == s && board[1][1] == s && board[2][2] == s) ||
        (board[0][2] == s && board[1][1] == s && board[2][0] == s);
}

bool MemoryBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}

unique_ptr<bgf::Board<char>> MemoryBoard::clone() const {
    return make_unique<MemoryBoard>(*this);
}

vector<bgf::Move<char>> MemoryBoard::get_valid_moves(char symbol) const {
    vector<bgf::Move<char>> moves;
    moves.reserve(9 - n_moves);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == Blank) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

MemoryConsoleUI::MemoryConsoleUI() :bgf::ConsoleUI<char>(3) {}
void MemoryConsoleUI::display_board_matrix(const vector<vector<char>>& matrix)const {
    if (matrix.empty() || matrix[0].empty()) return;
    int rows = static_cast<int>(matrix.size());
    int cols = static_cast<int>(matrix[0].size());
    cout << "\n";
    for (int j = 0; j < cols; ++j) {
        cout << setw(cell_width + 1) << j;
    }
    cout << "\n" << string((cell_width + 2) * cols, '-') << "\n";
    for (int i = 0; i < rows; ++i) {
        cout << setw(2) << i << " |";
        for (int j = 0; j < cols; ++j) {
            char val = (matrix[i][j] == ' ') ? ' ' : '?';
            cout << setw(cell_width) << val << " |";
        }
        cout << "\n" << string((cell_width + 2) * cols, '-') << "\n";
    }
    cout << "\n";
}


std::array<shared_ptr<bgf::Player<char>>, 2> MemoryConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}
optional<bgf::Move<char>> MemoryConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x = -1;
    int y = -1;

    while (true) {
        cout << player.get_name() << " (" << player.get_symbol() << "), enter row and column (0 to 2): ";
        if (cin >> x >> y) {
            if (x >= 0 && x < 3 && y >= 0 && y < 3) {
                return bgf::Move<char>(x, y, player.get_symbol());
            }
            cout << "Invalid input. Please enter two numbers between 0 and 2:\n";
        }
        else {
            cout << "Invalid input! Please enter two numbers.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}
