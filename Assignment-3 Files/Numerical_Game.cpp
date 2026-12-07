#include "Numerical_Game.h"
#include "BoardGame_Framework.h"
// ==================== NumericalBoard ====================
NumericalBoard::NumericalBoard() : Board(3 , 3 ,BLANK) {
    exist.assign(10 , false) ;
}

bool NumericalBoard::valid_num(const int &num) const {
    return  num >= 1 && num <= 9 &&!exist[num] && num%2 != n_moves%2;
    //first player starts with odd numbers (num%2 == 1) & n_moves starts with zero (n_moves%2 == 0)
    //then player has opposite parity of n_moves
}

bool NumericalBoard::valid_position(const int &x, const int &y) const {
    return in_bounds(x ,y) && board[x][y] == BLANK ;
}

bool NumericalBoard::update_board(const bgf::Move<int> &move) {
    int x = move.get_x() ;
    int y = move.get_y() ;
    int num = move.get_symbol();

    if (!valid_num(num) || !valid_position(x , y))
        return false ;

    board[x][y] = num ;
    exist[num] = true ;
    n_moves++ ;

    return true ;
}

bool NumericalBoard::is_draw(const bgf::Player<int> &player) const {
    return n_moves == 9 && !is_win(player) ;
}

bool NumericalBoard::is_win(const bgf::Player<int> &player) const {
    for (int i = 0; i < 3; ++i) {
        if ((board[i][0]+ board[i][1]+ board[i][2] == 15) ||
            (board[0][i]+ board[1][i]+ board[2][i] == 15)) {
            return true;
            }
    }

    return (board[0][0] + board[1][1] + board[2][2] == 15) ||
        (board[0][2] + board[1][1] + board[2][0] == 15);
}

// ==================== numericalConsoleUI ====================

numericalConsoleUI::numericalConsoleUI(const std::shared_ptr<NumericalBoard>& p) : ConsoleUI(3) , pt(p){}

void numericalConsoleUI::display_board_matrix(const std::vector<std::vector<int>> &matrix) const {
    if (matrix.empty() || matrix[0].empty()) return;

    int rows = static_cast<int>(matrix.size());
    int cols = static_cast<int>(matrix[0].size());

    std::cout << "\n    ";
    for (int j = 0; j < cols; ++j)
        std::cout << std::setw(cell_width) << j << "  ";
    std::cout << "\n   " << std::string((cell_width + 2) * cols, '-') << "\n";

    for (int i = 0; i < rows; ++i) {
        std::cout << std::setw(2) << i << " |";
        for (int j = 0; j < cols; ++j)
            if (matrix[i][j] != NumericalBoard::BLANK)
                std::cout << std::setw(cell_width) <<  matrix[i][j] << " |";
            else
                std::cout << std::setw(cell_width) << "    |";
        std::cout << "\n   " << std::string((cell_width + 2) * cols, '-') << "\n";
    }
    std::cout << std::endl;
}


std::array<std::shared_ptr<bgf::Player<int>>, 2> numericalConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, int symbol) -> std::shared_ptr<bgf::Player<int>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
            case bgf::PlayerType::HUMAN:
            default:
                return std::make_shared<bgf::Player<int>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player odd", 1),
        create_player("Player even", 0)
    };
}
void numericalConsoleUI::print_valid_numbers() const {
    bool first = true ;
    for (int num = 1 ; num <= 9 ; num++) {
        if (pt->valid_num(num)) {
            if (!first) std::cout << '-';
            std::cout << num;
            first = false ;
        }

    }
}

std::optional<bgf::Move<int>> numericalConsoleUI::get_human_move(const bgf::Player<int> &player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " enter x and y (0 to 2): ";

    while (!(std::cin >> x >> y) || !pt->valid_position(x , y)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }
    int num ;
    std::cout << "Valid numbers (";
    print_valid_numbers() ;
    std::cout << ") .";
    std::cout << '\n' << "Enter number : " ;
    while (!(std::cin >> num) || !pt->valid_num(num)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter valid number : " ;
    }
    return bgf::Move<int>(x, y, num);
    
}
