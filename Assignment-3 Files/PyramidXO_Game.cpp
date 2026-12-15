#include "PyramidXO_Game.h"

pyramidBoard::pyramidBoard() : bgf::Board<char>(3, 5, BLANK) {
    board[0][0] = board[0][1] = board[0][3] = board[0][4] = board[1][0] = board[1][4] = '#';
}

bool pyramidBoard::update_board(const bgf::Move<char> &move) {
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

bool pyramidBoard::undo_move(const bgf::Move<char> &move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool pyramidBoard::is_win(const bgf::Player<char> &player) const {
    char s = player.get_symbol();
    return (board[0][2] == s && board[1][1] == s && board[2][0] == s) ||
           (board[0][2] == s && board[1][3] == s && board[2][4] == s) ||
           (board[0][2] == s && board[1][2] == s && board[2][2] == s) ||
           (board[1][1] == s && board[1][2] == s && board[1][3] == s) ||
           (board[2][0] == s && board[2][1] == s && board[2][2] == s) ||
           (board[2][1] == s && board[2][2] == s && board[2][3] == s) ||
           (board[2][2] == s && board[2][3] == s && board[2][4] == s);
}

bool pyramidBoard::is_draw(const bgf::Player<char> &player) const {
    return n_moves == 9 && !is_win(player);
}

std::unique_ptr<bgf::Board<char> > pyramidBoard::clone() const {
    return std::make_unique<pyramidBoard>(*this);
}

std::vector<bgf::Move<char> > pyramidBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char> > moves;
    moves.reserve(9 - n_moves);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

char pyramidMinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

int pyramidMinimaxPlayer::minimax(bgf::Board<char> &sim_board, int depth, int alpha, int beta,
                                  bool is_maximizing) const {
    // Alpha_Beta pruning algorithm
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_win(self_probe)) return 10 - depth;
    if (sim_board.is_win(opp_probe)) return depth - 10;
    if (sim_board.is_draw(self_probe)) return 0;
    if (is_maximizing) {
        int best_score = std::numeric_limits<int>::min();
        for (const auto &move: sim_board.get_valid_moves(this->symbol)) {
            sim_board.update_board(move);
            int value = minimax(sim_board, depth + 1, alpha, beta, false);
            best_score = std::max(best_score, value);
            alpha = std::max(alpha, best_score);
            sim_board.undo_move(move);
            if (alpha >= beta) break;
        }
        return best_score;
    } else {
        int best_score = std::numeric_limits<int>::max();
        for (const auto &move: sim_board.get_valid_moves(opponent_symbol())) {
            sim_board.update_board(move);
            int value = minimax(sim_board, depth + 1, alpha, beta, true);
            best_score = std::min(best_score, value);
            beta = std::min(beta, best_score);
            sim_board.undo_move(move);
            if (alpha >= beta) break;
        }
        return best_score;
    }
}

pyramidMinimaxPlayer::pyramidMinimaxPlayer(std::string name, char symbol) : bgf::Player<char>(
    std::move(name), symbol, bgf::PlayerType::AI) {
}


std::optional<bgf::Move<char> > pyramidMinimaxPlayer::choose_move() {
    const bgf::Board<char> *board = this->get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<char> > sim_board = board->clone();
    if (!sim_board) return std::nullopt;

    std::vector<bgf::Move<char> > candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char> > best_move = std::nullopt;

    for (const auto &move: candidates) {
        sim_board->update_board(move);
        int score = minimax(*sim_board, 0, std::numeric_limits<int>::min(), std::numeric_limits<int>::max(), false);
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}


pyramidConsoleUI::pyramidConsoleUI() : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char> >, 2> pyramidConsoleUI::setup_players() {
    auto create_player = [this](const std::string &label, char symbol) -> std::shared_ptr<bgf::Player<char> > {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
            case bgf::PlayerType::RANDOM:
                return std::make_shared<bgf::RandomPlayer<char> >(name, symbol);
            case bgf::PlayerType::AI:
                return std::make_shared<pyramidMinimaxPlayer>(name, symbol);
            case bgf::PlayerType::HUMAN:
            default:
                return std::make_shared<bgf::Player<char> >(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

void pyramidConsoleUI::display_board_matrix(const std::vector<std::vector<char> > &matrix) const {
    if (matrix.empty()) return;
    const int rows = matrix.size();
    const int cols = matrix[0].size();

    std::cout << "\n   ";
    for (int j = 0; j < cols; ++j)
        std::cout << "  " << j << " ";
    std::cout << "\n";

    auto border = [&](int i) {
        std::cout << "   " << std::string(4 * (2 - i), ' ');
        for (int j = 2 - i; j <= 2 + i; ++j) std::cout << "----";
        std::cout << "-\n";
    };

    for (int i = 0; i < rows; ++i) {
        border(i);
        std::cout << std::setw(2) << i << " " << std::string(4 * (2 - i), ' ');
        for (int j = 2 - i; j <= 2 + i; ++j) std::cout << "| " << matrix[i][j] << " ";
        std::cout << "|\n";
    }
    border(rows - 1);
    std::cout << std::endl;
}

std::optional<bgf::Move<char> > pyramidConsoleUI::get_human_move(const bgf::Player<char> &player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
            << "), enter x (0-2) and y (0-4):  ";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 4) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2 for x and between 0 and 4 for y: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
