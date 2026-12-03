#include "Numerical_Game.h"


NumericalBoard::NumericalBoard() : Board(3 , 3 ,BLANK) {
    exist.assign(10 , false) ;
}

bool NumericalBoard::valid_num(const int &num) {
    return  num >= 1 && num <= 9 &&!exist[num] && num%2 != n_moves%2;
}

bool NumericalBoard::update_board(const bgf::Move<int> &move) {
    int x = move.get_x() ;
    int y = move.get_y() ;
    int num = move.get_symbol();

    if (!in_bounds(x ,y) || !valid_num(num)|| board[x][y] != BLANK)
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

numericalConsoleUI::numericalConsoleUI() : ConsoleUI(3) {}

void numericalConsoleUI::display_board_matrix(const std::vector<std::vector<int>> &matrix) const {
    if (matrix.empty() || matrix[0].empty()) return;

    int rows = static_cast<int>(matrix.size());
    int cols = static_cast<int>(matrix[0].size());

    std::cout << "\n    ";
    for (int j = 0; j < cols; ++j)
        std::cout << std::setw(cell_width + 1) << j;
    std::cout << "\n   " << std::string((cell_width + 2) * cols, '-') << "\n";

    for (int i = 0; i < rows; ++i) {
        std::cout << std::setw(2) << i << " |";
        for (int j = 0; j < cols; ++j)
            if (matrix[i][j] != -15)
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

std::optional<bgf::Move<int>> numericalConsoleUI::get_human_move(const bgf::Player<int> &player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " enter x and y (0 to 2): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }
    int num ;
    std::cout << '\n' << "Enter number : " ;
    while (!(std::cin >> num) || num%2 != player.get_symbol()) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter valid number not used yet : \n";
    }
    return bgf::Move<int>(x, y, num);
}



