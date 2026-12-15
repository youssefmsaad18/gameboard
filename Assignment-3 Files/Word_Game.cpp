#include"Word_Game.h"
#include <fstream>
#include<iostream>
#include <cctype>

#include "FiveByFive_Game.h"
using namespace std;

namespace {
    char normalize_char(char c) {
        return static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    }
}

WordBoard::WordBoard() :bgf::Board<char>(3, 3, Blank) {
    load_dictionary("dic.txt");
}
void WordBoard::load_dictionary(const std::string& file_name) {
    dictionary.clear();

    const std::string candidates[] = {
        file_name,
        "../" + file_name,
        "../../" + file_name,
        "Assignment-3 Files/" + file_name,
        "../Assignment-3 Files/" + file_name,
        "../../Assignment-3 Files/" + file_name
    };

    std::ifstream in;
    bool opened = false;

    for (const std::string& path : candidates) {
        in.clear();
        in.open(path);
        if (in.is_open()) {
            opened = true;
            break;
        }
    }

    if (!opened) {
        std::cerr << "Unable to open file " << file_name << "\n";
        return;
    }

    std::string oWord;
    while (in >> oWord) {
        std::string cleanWord;
        for (std::size_t i = 0; i < oWord.length(); ++i) {
            if (std::isalpha(static_cast<unsigned char>(oWord[i]))) {
                cleanWord.push_back(normalize_char(oWord[i]));
            }
        }
        if (cleanWord.length() == 3) {
            dictionary.insert(cleanWord);
        }
    }
}

bool WordBoard::is_valid_word(const std::string& word) const {
    if (word.length() != 3) {
        return false;
    }
    for (int i = 0; i < 3; ++i) {
        if (word[i] == Blank || !isalpha(static_cast<unsigned char>(word[i]))) {
            return false;
        }
    }
    return dictionary.find(word) != dictionary.end();
}
bool WordBoard::update_board(const bgf::Move<char>& move) {
    int row = move.get_x();
    int col = move.get_y();
    char c = normalize_char(move.get_symbol());
    if (row < 0 || row >= 3 || col < 0 || col >= 3) {
        return false;
    }
    if (board[row][col] != Blank) {
        return false;
    }
    if (!isalpha(static_cast<unsigned char>(c))) {
        return false;
    }
    board[row][col] = c;
    ++n_moves;
    return true;
}

bool WordBoard::is_win(const bgf::Player<char>& player) const {
    (void)player;
    for (int i = 0; i < 3; ++i) {
        string rowWord;
        rowWord.push_back((board[i][0]));
        rowWord.push_back((board[i][1]));
        rowWord.push_back((board[i][2]));
        if (is_valid_word(rowWord)) {
            return true;
        }
        string colWord;
        colWord.push_back(board[0][i]);
        colWord.push_back(board[1][i]);
        colWord.push_back(board[2][i]);
        if (is_valid_word(colWord)) {
            return true;
        }
    }
    string mainDiag;
    mainDiag.push_back(board[0][0]);
    mainDiag.push_back(board[1][1]);
    mainDiag.push_back(board[2][2]);
    if (is_valid_word(mainDiag)) {
        return true;
    }
    string antiDiag;
    antiDiag.push_back(board[0][2]);
    antiDiag.push_back(board[1][1]);
    antiDiag.push_back(board[2][0]);
    if (is_valid_word(antiDiag)) {
        return true;
    }
    return false;
}

bool WordBoard::is_lose(const bgf::Player<char>& player) const {
    (void)player;
    return false;
}

bool WordBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves >= 3 * 3 && !is_win(player);
}

bool WordBoard::undo_move(const bgf::Move<char>& move) {
    int row = move.get_x();
    int col = move.get_y();
    if (row < 0 || row >= 3 || col < 0 || col >= 3) {
        return false;
    }
    if (board[row][col] == Blank) {
        return false;
    }
    board[row][col] = Blank;
    if (n_moves > 0) {
        --n_moves;
    }
    return true;
}

std::unique_ptr<bgf::Board<char> > WordBoard::clone() const {
    return std::make_unique<WordBoard>(*this);
}
std::vector<bgf::Move<char> > WordBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char> > moves;
    char c = normalize_char(symbol);
    if (!isalpha(static_cast<unsigned char>(c))) {
        c = 'A';
    }
    for (int row = 0; row < 3; ++row) {
        for (int col = 0; col < 3; ++col) {
            if (board[row][col] == Blank) {
                moves.emplace_back(row, col, c);
            }
        }
    }
    return moves;
}
WordConsoleUI::WordConsoleUI() = default;

void WordConsoleUI::display_board_matrix(const std::vector<std::vector<char> >& matrix) const {
    cout << "\n 0 1 2\n";
    for (size_t row = 0; row < matrix.size(); ++row) {
        cout << row << " ";
        for (size_t col = 0; col < matrix[row].size(); ++col) {
            cout << matrix[row][col];
            if (col + 1 < matrix[row].size()) {
                cout << "|";
            }
        }
        cout << "\n";
        if (row + 1 < matrix.size()) {
            cout << " ---\n";
        }
    }
    cout << "\n";
}
std::array<std::shared_ptr<bgf::Player<char>>, 2> WordConsoleUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;

    std::string name1 = prompt_player_name("Player 1");
    bgf::PlayerType type1 = prompt_player_type("Player 1");
    if (type1 == bgf::PlayerType::HUMAN) {
        players[0] = std::make_shared<bgf::Player<char>>(name1, 'A', type1);
    }
    else {
        players[0] = std::make_shared<WordAIPlayer>();
    }

    std::string name2 = prompt_player_name("Player 2");
    bgf::PlayerType type2 = prompt_player_type("Player 2");
    if (type2 == bgf::PlayerType::HUMAN) {
        players[1] = std::make_shared<bgf::Player<char>>(name2, 'B', type2);
    }
    else {
        players[1] = std::make_shared<WordAIPlayer>();
    }

    return players;
}
optional<bgf::Move<char> > WordConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int row = -1;
    int col = -1;
    char c = ' ';

    cout << player.get_name() << ",enter row ,col ,and letter: ";
    if (!(cin >> row >> col >> c)) {
        return nullopt;
    }
    c = normalize_char(c);
    return bgf::Move<char>(row, col, c);
}
WordAIPlayer::WordAIPlayer() :bgf::Player<char>("AI", ' ', bgf::PlayerType::AI) {}

std::optional<bgf::Move<char> > WordAIPlayer::choose_move() {
    const auto* b = get_board_ptr();
    if (!b) {
        return nullopt;
    }
    auto tempBoard = b->clone();
    for (int row = 0; row < 3; ++row) {
        for (int col = 0; col < 3; ++col) {
            if (tempBoard->get_cell(row, col) == ' ') {
                for (char c = 'A'; c <= 'Z'; ++c) {
                    bgf::Move<char> candidate(row, col, c);
                    if (tempBoard->update_board(candidate)) {
                        bool wins = b->is_win(*this);
                        tempBoard->undo_move(candidate);
                        if (wins) {
                            return candidate;
                        }
                    }
                }
            }
        }
    }
    auto moves = b->get_valid_moves('A');
    if (moves.empty()) {
        return nullopt;
    }
    return moves[0];
}