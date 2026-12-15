#include "FourInARow_Game.h"

FIARBoard::FIARBoard()
    : Board<char>(6, 7, BLANK) {
}

std::unique_ptr<bgf::Board<char> > FIARBoard::clone() const {
    return std::make_unique<FIARBoard>(*this);
}

bool FIARBoard::update_board(const bgf::Move<char> &move) {
    int x = move.get_x();
    int y = nextY[x];
    char sym = move.get_symbol();

    if (!in_bounds(y, x)) return false;
    y = rows - 1 - y;
    board[y][x] = sym;
    lastX = y;
    lastY = x;
    nextY[x]++;
    n_moves++;
    return true;
}

int FIARBoard::check_fiar(int x, int y, int dx, int dy, char sym) const {
    int newX = x + dx;
    int newY = y + dy;
    if (!in_bounds(newX, newY) || board[newX][newY] != sym) return 0;

    return 1 + check_fiar(newX, newY, dx, dy, sym);
}

bool FIARBoard::is_win(const bgf::Player<char> &player) const {
    char sym = player.get_symbol();
    if (1 + check_fiar(lastX, lastY, 1, 0, sym) +
        check_fiar(lastX, lastY, -1, 0, sym) >= 4) return true;

    if (1 + check_fiar(lastX, lastY, 0, 1, sym) +
        check_fiar(lastX, lastY, 0, -1, sym) >= 4) return true;

    if (1 + check_fiar(lastX, lastY, 1, 1, sym) +
        check_fiar(lastX, lastY, -1, -1, sym) >= 4) return true;

    if (1 + check_fiar(lastX, lastY, -1, 1, sym) +
        check_fiar(lastX, lastY, 1, -1, sym) >= 4) return true;

    return false;
}

bool FIARBoard::is_draw(const bgf::Player<char> &player) const {
    return n_moves >= 6*7;
}

std::vector<bgf::Move<char>> FIARBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    for (int i = 0; i < columns; i++) {
        if (nextY[i] < rows) moves.emplace_back(i, 0, symbol);
    }
    return moves;
}

bool FIARBoard::undo_move(const bgf::Move<char> &move) {
    if (n_moves <= 0) return false;

    board[lastX][lastY] = BLANK;
    nextY[lastY]--;
    n_moves--;
    return true;
}

FIARMinimaxPlayer::FIARMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {
}

char FIARMinimaxPlayer::opponent_symbol() const {
    return (symbol == 'X') ? 'O' : 'X';
}

int FIARMinimaxPlayer::minimax(bgf::Board<char> &sim_board, int depth, bool is_maximizing) const {
    bgf::Player<char> self = bgf::Player<char>(name, symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp = bgf::Player<char>("", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_win(self)) return 10 - depth;
    if (sim_board.is_win(opp)) return depth - 10;
    if (sim_board.is_draw(self)) return 0;

    if (is_maximizing) {
        int best_score = std::numeric_limits<int>::min();
        for (const auto& move : sim_board.get_valid_moves(this->symbol)) {
            sim_board.update_board(move);
            best_score = std::max(best_score, minimax(sim_board, depth + 1, false));
            sim_board.undo_move(move);
        }
        return best_score;
    } else {
        int best_score = std::numeric_limits<int>::max();
        for (const auto& move : sim_board.get_valid_moves(opponent_symbol())) {
            sim_board.update_board(move);
            best_score = std::min(best_score, minimax(sim_board, depth + 1, true));
            sim_board.undo_move(move);
        }
        return best_score;
    }
}

std::optional<bgf::Move<char>> FIARMinimaxPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim_board = board->clone();
    if (!sim_board) return std::nullopt;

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

FIARConsoleUI::FIARConsoleUI()
    : bgf::ConsoleUI<char>(7) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FIARConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
            case bgf::PlayerType::RANDOM:
                return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
            case bgf::PlayerType::AI:
                return std::make_shared<FIARMinimaxPlayer>(name, symbol);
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

std::optional<bgf::Move<char>> FIARConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter desired column (0 - 6): ";

    while (!(std::cin >> x) || x < 0 || x > cell_width) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 6: ";
    }

    return bgf::Move<char>(x, 0, player.get_symbol());
}

