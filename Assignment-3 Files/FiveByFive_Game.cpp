#include "FiveByFive_Game.h"
#include<iostream>
using namespace std;

FiveByFiveBoard::FiveByFiveBoard() :bgf::Board<char>(5, 5, Blank) {}
int FiveByFiveBoard::count(char symbol) const {
    int count = 0;

    for (int i = 0; i < 5; i++) {
        for (int j = 0; j <= 2; j++) {
            if (board[i][j] == symbol && board[i][j + 1] == symbol && board[i][j + 2] == symbol) {
                count++;
            }
        }
    }
    for (int i = 0; i <= 2; i++) {
        for (int j = 0; j < 5; j++) {
            if (board[i][j] == symbol && board[i + 1][j] == symbol && board[i + 2][j] == symbol) {
                count++;
            }
        }
    }
    for (int i = 0; i <= 2; i++) {
        for (int j = 0; j <= 2; j++) {
            if (board[i][j] == symbol && board[i + 1][j + 1] == symbol && board[i + 2][j + 2] == symbol) {
                count++;
            }
        }
    }
    for (int i = 0; i <= 2; i++) {
        for (int j = 2; j < 5; j++) {
            if (board[i][j] == symbol && board[i + 1][j - 1] == symbol && board[i + 2][j - 2] == symbol) {
                count++;
            }
        }
    }
    return count;

}

bool FiveByFiveBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();
    if (x < 0 || x >= 5 || y < 0 || y >= 5) {
        return false;
    }
    if (symbol == Blank || board[x][y] != Blank) {
        return false;
    }
    board[x][y] = symbol;
    n_moves++;
    return true;
}

bool FiveByFiveBoard::is_win(const bgf::Player<char>& player) const {
    if (n_moves < 24) {
        return false;
    }
    char symbol1 = player.get_symbol();
    char symbol2 = (symbol1 == 'X' || symbol1 == 'x') ? 'O' : 'X';
    return count(symbol1) > count(symbol2);

}
bool FiveByFiveBoard::is_lose(const bgf::Player<char>& player) const {
    if (n_moves < 24) {
        return false;
    }
    char symbol1 = player.get_symbol();
    char symbol2 = (symbol1 == 'X' || symbol1 == 'x') ? 'O' : 'X';
    return count(symbol1) < count(symbol2);

}

bool FiveByFiveBoard::is_draw(const bgf::Player<char>& player) const {
    if (n_moves < 24) {
        return false;
    }
    char symbol1 = player.get_symbol();
    char symbol2 = (symbol1 == 'X' || symbol1 == 'x') ? 'O' : 'X';
    return count(symbol1) == count(symbol2);

}

std::vector<std::vector<char> > FiveByFiveBoard::get_display_matrix() const {
    return board;
}

bool FiveByFiveBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    if (x < 0 || x >= 5 || y < 0 || y >= 5) {
        return false;
    }
    if (board[x][y] == Blank) {
        return false;
    }
    board[x][y] = Blank;
    if (n_moves > 0) {
        n_moves--;
    }
    return true;
}

std::unique_ptr<bgf::Board<char> > FiveByFiveBoard::clone() const {
    auto  copy = make_unique<FiveByFiveBoard>();
    copy->board = board;
    copy->n_moves = n_moves;
    return copy;
}

std::vector<bgf::Move<char> > FiveByFiveBoard::get_valid_moves(char symbol) const {
    vector<bgf::Move<char> > moves;
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (board[i][j] == Blank) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}
FiveByFiveConsoleUI::FiveByFiveConsoleUI() :bgf::ConsoleUI<char>(3) {}

void FiveByFiveConsoleUI::display_board_matrix(const std::vector<std::vector<char> >& matrix) const {
    if (matrix.empty() || matrix[0].empty()) {
        return;
    }
    int rows = static_cast<int>(matrix.size());
    int cols = static_cast<int>(matrix[0].size());
    int cellWidth = 1;
    cout << "\n";
    for (int j = 0; j < cols; j++) {
        cout << setw(cellWidth + 2) << j;
    }
    cout << "\n" << string((cellWidth + 3) * cols + 3, '-') << "\n";
    for (int i = 0; i < rows; i++) {
        cout << setw(2) << i << "|";
        for (int j = 0; j < cols; j++) {
            cout << setw(cellWidth + 1) << matrix[i][j] << " |";
        }
        cout << "\n" << string((cellWidth + 3) * cols + 3, '-') << "\n";
    }
    cout << "\n";
}

std::array<std::shared_ptr<bgf::Player<char> >, 2> FiveByFiveConsoleUI::setup_players() {
    array<shared_ptr<bgf::Player<char> >, 2> players;
    auto make_player = [](const string& name, char symbol, bgf::PlayerType playerType)->std::shared_ptr<bgf::Player<char> > {
        if (playerType == bgf::PlayerType::RANDOM) {
            return make_shared<bgf::RandomPlayer<char>>(name, symbol);
        }
        if (playerType == bgf::PlayerType::AI) {
            return make_shared<FiveByFiveAIPlayer>(name, symbol);
        }
        return make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        };
    string name1 = prompt_player_name("Player 1");
    bgf::PlayerType type1 = prompt_player_type("Player 1");
    players[0] = make_player(name1, 'X', type1);

    string name2 = prompt_player_name("Player 2");
    bgf::PlayerType type2 = prompt_player_type("Player 2");
    players[1] = make_player(name2, 'O', type2);

    return players;
}

std::optional<bgf::Move<char> > FiveByFiveConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x = -1;
    int y = -1;
    while (true) {
        cout << player.get_name() << "(" << player.get_symbol() << "),enter row and column:";
        if (cin >> x >> y) {
            if (x >= 0 && x < 5 && y >= 0 && y < 5) {
                return bgf::Move<char>(x, y, player.get_symbol());
            }
            cout << "Invaid input.Please enter two nums from 0 and 4.\n";
        }
        else {
            cout << "Invalid input.Please enter two nums \n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

    }
}

FiveByFiveAIPlayer::FiveByFiveAIPlayer(string name, char symbol) :bgf::Player<char>(move(name), symbol, bgf::PlayerType::AI) {}

std::optional<bgf::Move<char> > FiveByFiveAIPlayer::choose_move() {
    const auto* baseBoard = get_board_ptr();
    const auto* memBoard = dynamic_cast<const FiveByFiveBoard*>(baseBoard);
    if (!memBoard) {
        return nullopt;
    }
    char mySymbol = get_symbol();
    auto move = memBoard->get_valid_moves(mySymbol);
    if (move.empty()) {
        return nullopt;
    }
    int best = -1;
    bgf::Move<char> bestMove = move.front();
    for (const auto& move : move) {
        auto temp = memBoard->clone();
        auto* tempFive = dynamic_cast<FiveByFiveBoard*>(temp.get());
        if (!tempFive) {
            continue;
        }
        int before = tempFive->count(mySymbol);
        if (tempFive->update_board(move)) {
            int after = tempFive->count(mySymbol);
            int gain = after - before;
            if (gain > best) {
                best = gain;
                bestMove = move;
            }
        }
    }
    return bestMove;

}