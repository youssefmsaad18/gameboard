#include "SUS_Game.h"

SUSBoard::SUSBoard()
    : bgf::Board<char>(3, 3, BLANK) {
}

bool SUSBoard::update_board(const bgf::Move<char> &move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) return false;

    board[x][y] = sym;
    n_moves++;

    checkSUS(move);

    return true;
}

void SUSBoard::checkSUS(const bgf::Move<char> &move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();
    int counter = 0;

    if (!linesScored[3+y] && board[0][y] == 'S' && board[1][y] == 'U' && board[2][y] == 'S') {
        linesScored[3+y] = true;
        recentLines.push_back(3+y);
        updateScore(sym);
        counter++;
    }
    if (!linesScored[x] && board[x][0] == 'S' && board[x][1] == 'U' && board[x][2] == 'S') {
        linesScored[x] = true;
        recentLines.push_back(x);
        updateScore(sym);
        counter++;
    }

    if (!linesScored[6] && board[0][0] == 'S' && board[1][1] == 'U' && board[2][2] == 'S') {
        linesScored[6] = true;
        recentLines.push_back(6);
        updateScore(sym);
        counter++;
    }
    if (!linesScored[7] && board[2][0] == 'S' && board[1][1] == 'U' && board[0][2] == 'S') {
        linesScored[7] = true;
        recentLines.push_back(7);
        updateScore(sym);
        counter++;
    }

    amountChanged.push_back(counter);
}

void SUSBoard::updateScore(char symbol) {
    if (symbol == 'S') {
        recentScorer.push_back(0);
        scores[0]++;
    }
    else {
        recentScorer.push_back(1);
        scores[1]++;
    }
}

bool SUSBoard::undo_move(const bgf::Move<char> &move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK || amountChanged.empty()) return false;

    board[x][y] = BLANK;
    n_moves--;

    int changes = amountChanged.back();

    for (int i = 0; i < changes; i++) {
        linesScored[recentLines.back()] = false;
        recentLines.pop_back();
        scores[recentScorer.back()]--;
        recentScorer.pop_back();
    }

    amountChanged.pop_back();
    return true;
}

bool SUSBoard::is_win(const bgf::Player<char> &player) const {
    if (n_moves != 9) return false;
    if (player.get_symbol() == 'S') {
        return scores[0] > scores[1];
    }
    return scores[1] > scores[0];
}

bool SUSBoard::is_draw(const bgf::Player<char> &player) const {
    if (n_moves != 9) return false;
    return scores[0] == scores[1];
}

bool SUSBoard::is_lose(const bgf::Player<char>& player) const {
    if (n_moves != 9) return false;
    if (player.get_symbol() == 'S') {
        return scores[1] > scores[0];
    }
    return scores[0] > scores[1];
}

std::unique_ptr<bgf::Board<char>> SUSBoard::clone() const {
    return std::make_unique<SUSBoard>(*this);
}

std::vector<bgf::Move<char> > SUSBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(9 - n_moves);

    for (int x = 0; x < get_rows(); x++) {
        for (int y = 0; y < get_columns(); y++) {
            if (board[x][y] == BLANK) {
                moves.emplace_back(x, y, symbol);
            }
        }
    }

    return moves;
}

SUSMinimaxPlayer::SUSMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

char SUSMinimaxPlayer::opponent_symbol() const {
    return (symbol == 'S') ? 'U' : 'S';
}

int SUSMinimaxPlayer::minimax(bgf::Board<char> &sim_board, int depth, bool is_maximizing) const {
    bgf::Player<char> self = bgf::Player<char>(name, symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp = bgf::Player<char>("", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.get_n_moves() == 9) {
        if (sim_board.is_win(self)) return 10 - depth;
        if (sim_board.is_win(opp)) return depth - 10;
        if (sim_board.is_draw(self)) return 0;
    }

    if (is_maximizing) {
        int best_score = std::numeric_limits<int>::min();
        for (const auto& move : sim_board.get_valid_moves(this->symbol)) {
            sim_board.update_board(move);
            best_score = std::max(best_score, minimax(sim_board, depth + 1, false));
            sim_board.undo_move(move);
        }
        return best_score;
    }
    else {
        int best_score = std::numeric_limits<int>::max();
        for (const auto& move : sim_board.get_valid_moves(opponent_symbol())) {
            sim_board.update_board(move);
            best_score = std::min(best_score, minimax(sim_board, depth + 1, true));
            sim_board.undo_move(move);
        }
        return best_score;
    }
}

std::optional<bgf::Move<char>> SUSMinimaxPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim_board = board->clone();
    if (!sim_board) return std::nullopt;

    if (board->get_n_moves() == 9) return std::nullopt;

    std::vector<bgf::Move<char>> candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto& move : candidates) {
        sim_board->update_board(move);
        int score = minimax(*sim_board, 0, false);
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}

SUSConsoleUI::SUSConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> SUSConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
            case bgf::PlayerType::RANDOM:
                return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
            case bgf::PlayerType::AI:
                return std::make_shared<SUSMinimaxPlayer>(name, symbol);
            case bgf::PlayerType::HUMAN:
            default:
                return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player S", 'S'),
        create_player("Player U", 'U')
    };
}

std::optional<bgf::Move<char>> SUSConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 2): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
