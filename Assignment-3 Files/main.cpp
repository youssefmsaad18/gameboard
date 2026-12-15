#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "Numerical_Game.h"
#include "InfinityXO_Game.h"
#include "PyramidXO_Game.h"
#include <iostream>

#include "fourxfour.h"

void play_xo() {
    auto ui = std::make_shared<XOConsoleUI>();
    auto board = std::make_shared<XOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_numerical() {
    auto board = std::make_shared<NumericalBoard>();
    auto ui = std::make_shared<numericalConsoleUI>(board);
    auto players = ui->setup_players();

    bgf::GameEngine<int> game(board, players, ui);
    game.run();
}

void play_infinity() {
    auto ui = std::make_shared<InfinityConsoleUI>();
    auto board = std::make_shared<InfinityBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_pyramid() {
    auto ui = std::make_shared<pyramidConsoleUI>();
    auto board = std::make_shared<pyramidBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_fourxfour() {
    auto ui = std::make_shared<fourxfourConsoleUI>();
    auto board = std::make_shared<fourxfourBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
int main() {
    while (true) {
        std::cout << "\n==============================\n"
                << "   FCAI Board Games Menu\n"
                << "==============================\n"
                << "1. Classic X-O (3x3)\n"
                << "2. Numerical tic tac toe (3x3)\n"
                << "3. Infinity tic tac toe (3x3)\n"
                << "4. Pyramid tic tac toe \n"
                << "5. 4x4 tic tac toe \n"
                << "0. Exit\n"
                << "Choose a game: ";

        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0) break;

        switch (choice) {
            case 1:
                play_xo();
                break;
            case 2:
                play_numerical();
                break ;
            case 3:
                play_infinity();
                break ;
            case 4:
                play_pyramid() ;
                break ;
            case 5 :
                play_fourxfour() ;
                break;
            default:
                std::cout << "Invalid choice. Try again.\n";
                break;
        }
    }
    return 0;
}
