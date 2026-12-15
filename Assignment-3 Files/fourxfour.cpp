#include "fourxfour.h"

fourxfourBoard::fourxfourBoard() : bgf::Board<char>(4, 4, BLANK) {
    for (int i = 0; i < 4; i++)
        board[0][i] = i & 1 ? 'X' : 'O';
    for (int i = 0; i < 4; i++)
        board[3][i] = i & 1 ? 'O' : 'X';
}

bool fourxfourBoard::update_board(const bgf::Move<char> &move) {
    if (!move.has_origin()) return false;
    int x = move.get_x();
    int fx = *move.get_from_x();
    int y = move.get_y();
    int fy = *move.get_from_y();
    char sym = move.get_symbol();
    if (!in_bounds(x, y) || board[x][y] != BLANK) { return false; }
    if (!in_bounds(fx, fy) || board[fx][fy] != sym) { return false; }

    if (std::abs(x - fx) + std::abs(y - fy) != 1) {
        return false;
    }

    board[x][y] = sym;
    board[fx][fy] = BLANK;
    n_moves++;
    return true;
}

bool fourxfourBoard::undo_move(const bgf::Move<char> &move) {
    if (!move.has_origin()) return false;
    int x = move.get_x();
    int fx = *move.get_from_x();
    int y = move.get_y();
    int fy = *move.get_from_y();
    char sym = move.get_symbol();
    if (!in_bounds(x, y) || board[x][y] != sym) return false;
    if (!in_bounds(fx, fy) || board[fx][fy] != BLANK) return false;

    board[fx][fy] = sym;
    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool fourxfourBoard::is_win(const bgf::Player<char> &player) const {
    char c = player.get_symbol();
    for (int i = 0; i < 4; ++i) {
        if (board[i][0] == c && board[i][1] == c && board[i][2] == c ||
            board[i][1] == c && board[i][2] == c && board[i][3] == c ||
            board[0][i] == c && board[1][i] == c && board[2][i] == c ||
            board[1][i] == c && board[2][i] == c && board[3][i] == c) {
            return true;
        }
    }
    return ((board[2][0] == c && board[1][1] == c && board[0][2] == c) ||
            (board[2][1] == c && board[1][2] == c && board[0][3] == c) ||
            (board[3][0] == c && board[2][1] == c && board[1][2] == c) ||
            (board[3][1] == c && board[2][2] == c && board[1][3] == c) ||
            (board[0][1] == c && board[1][2] == c && board[2][3] == c) ||
            (board[1][1] == c && board[2][2] == c && board[3][3] == c) ||
            (board[0][0] == c && board[1][1] == c && board[2][2] == c) ||
            (board[1][0] == c && board[2][1] == c && board[3][2] == c));
}

bool fourxfourBoard::is_draw(const bgf::Player<char> &player) const {
    return false;
}

std::unique_ptr<bgf::Board<char> > fourxfourBoard::clone() const {
    return std::make_unique<fourxfourBoard>(*this);
}

std::vector<bgf::Move<char> > fourxfourBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char> > moves;
    const std::pair<int, int> d[] = {{-1, 0}, {+1, 0}, {0, -1}, {0, +1}};

    for (int x = 0; x < 4; ++x) {
        for (int y = 0; y < 4; ++y) {
            if (board[x][y] == symbol) {
                for (auto [nx , ny]: d) {
                    nx += x;
                    ny += y;
                    if (in_bounds(nx, ny) && board[nx][ny] == BLANK) {
                        moves.emplace_back(nx, ny, symbol, x, y);
                    }
                }
            }
        }
    }
    return moves;
}

char fourxfourMinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

int fourxfourMinimaxPlayer::minimax(bgf::Board<char> &sim_board, int depth, int alpha, int beta,
                                    bool is_maximizing) const {
    // Alpha_Beta pruning algorithm
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_win(self_probe)) return 100 - depth;
    if (sim_board.is_win(opp_probe)) return depth - 100;
    if (sim_board.is_draw(self_probe)) return 0;
    if (depth >= 10) return 0;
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

fourxfourMinimaxPlayer::fourxfourMinimaxPlayer(std::string name, char symbol) : bgf::Player<char>(
    std::move(name), symbol, bgf::PlayerType::AI) {
}

std::optional<bgf::Move<char> > fourxfourMinimaxPlayer::choose_move() {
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

fourxfourConsoleUI::fourxfourConsoleUI() : bgf::ConsoleUI<char>(4) {
}

std::array<std::shared_ptr<bgf::Player<char> >, 2> fourxfourConsoleUI::setup_players() {
    auto create_player = [this](const std::string &label, char symbol) -> std::shared_ptr<bgf::Player<char> > {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
            case bgf::PlayerType::RANDOM:
                return std::make_shared<bgf::RandomPlayer<char> >(name, symbol);
            case bgf::PlayerType::AI:
                return std::make_shared<fourxfourMinimaxPlayer>(name, symbol);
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

std::optional<bgf::Move<char> > fourxfourConsoleUI::get_human_move(const bgf::Player<char> &player) {
    int fx, fy, x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
            << "), enter fx and fy from 0 to 3 (from position) and x and y from 0 to 3 (to position) : ";

    while (!(std::cin >> fx >> fy >> x >> y) || x < 0 || x > 3 || y < 0 || y > 3 || fx < 0 || fx > 3 || fy < 0 || fy >
           3) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter four numbers between 0 and 3: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol(), fx, fy);
}
