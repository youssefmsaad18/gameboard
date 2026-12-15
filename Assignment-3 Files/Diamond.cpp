#include "Diamond_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include<cstdlib>

// ==================== DiamondBoard ====================

DiamondBoard::DiamondBoard()
    : bgf::Board<char>(5, 5, BLANK) {
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (abs(i - 2) + abs(j - 2) > 2) {
                board[i][j] = INVALID;
            }
        }
    }
}

bool DiamondBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool DiamondBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] != move.get_symbol()) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}
bool DiamondBoard::validation(int x, int y, int dx, int dy,
    int len, char symbol) const {
    for (int k = 0; k < len; k++) {
        int nx = x + k * dx;
        int ny = y + k * dy;
        if (!in_bounds(nx, ny)) {
            return false;
        }
        if (board[nx][ny] != symbol) {
            return false;
        }
    }
    return true;
}
bool DiamondBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();
    int dx[] = { 0,1,1,1 };
    int dy[] = { 1,0,1,-1 };
    bool has4[4] = {}, has3[4] = {};
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            for (int d = 0; d < 4; d++) {
                if (validation(i, j, dx[d], dy[d], 3, s)) {
                    has3[d] = true;
                }
                if (validation(i, j, dx[d], dy[d], 4, s)) {
                    has4[d] = true;
                }
            }

        }
    }
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            if (i != j && has3[i] && has4[j]) {
                return true;
            }
        }
    }

    return false;

}

bool DiamondBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 13 && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> DiamondBoard::clone() const {
    return std::make_unique<DiamondBoard>(*this);
}

std::vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(13 - n_moves);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

// ==================== DiamondMinmaxPlayer ====================

DiamondMinmaxPlayer::DiamondMinmaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

char DiamondMinmaxPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

int DiamondMinmaxPlayer::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing,int alpha ,int beta) const {
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_win(self_probe)) return 100 - depth;
    if (sim_board.is_win(opp_probe)) return depth - 100;
    if (sim_board.is_draw(self_probe)) return 0;

    if (is_maximizing) {
        int best_score = std::numeric_limits<int>::min();
        for (const auto& move : sim_board.get_valid_moves(this->symbol)) {
            if (!sim_board.update_board(move)) {
                continue;
            }
            int score = minimax(
                sim_board, depth + 1, false, alpha, beta
            );
            sim_board.undo_move(move);
            best_score = std::max(best_score, score);
            alpha = std::max(alpha, best_score);
            if (alpha >= beta) {
                break;
            }
        }
        return best_score;
    }
    else {
        int best_score = std::numeric_limits<int>::max();
        for (const auto& move : sim_board.get_valid_moves(opponent_symbol())) {

            if (!sim_board.update_board(move)) {
                continue;
            }
            int score = minimax(
                sim_board, depth + 1, true, alpha, beta
            );
            sim_board.undo_move(move);
            best_score = std::min(best_score, score);
            beta = std::min(beta, best_score);
            if (alpha >= beta) {
                break;
            }
        }
        return best_score;
    }
}

std::optional<bgf::Move<char>> DiamondMinmaxPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim_board = board->clone();
    if (!sim_board) return std::nullopt;

    auto candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty())
        return std::nullopt;

    int best_score = std::numeric_limits<int>::min();

    int alpha = std::numeric_limits<int>::min();
    int beta = std::numeric_limits<int>::max();

    std::optional<bgf::Move<char>> best_move = std::nullopt;
    for (const auto& move : candidates) {

        if (!sim_board->update_board(move))
            continue;

        int score = minimax(
            *sim_board, 0, false, alpha, beta
        );

        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }

        alpha = std::max(alpha, best_score);
    }

    return best_move;
}

// ==================== DiamondConsoleUI ====================

DiamondConsoleUI::DiamondConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> DiamondConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<DiamondMinmaxPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> DiamondConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 4): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 4 || y < 0 || y > 4) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 4: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}