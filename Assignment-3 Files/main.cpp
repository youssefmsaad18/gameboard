#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include"misere.h"
#include"Diamond_Game.h"
#include"Numerical_Game.h"
#include"Memory_Game.h"
#include "SUS_Game.h"
#include "FourInARow_Game.h"
#include "FiveByFive_Game.h"
#include "Word_Game.h"
#include "InfinityXO_Game.h"
#include "PyramidXO_Game.h"
#include "fourxfour.h"

#include <iostream>

using namespace std;
void play_xo() {
    auto ui = std::make_shared<XOConsoleUI>();
    auto board = std::make_shared<XOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void  play_memory() {
    auto ui = make_shared<MemoryConsoleUI>();
    auto board = std::make_shared<MemoryBoard>();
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

void play_misere() {
    auto ui = make_shared<MisereConsoleUI>();
    auto board = make_shared<MisereBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_Diamond() {
    auto ui = make_shared<DiamondConsoleUI>();
    auto board = make_shared<DiamondBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_fiar() {
    auto ui = std::make_shared<FIARConsoleUI>();
    auto board = std::make_shared<FIARBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_sus() {
    auto ui = std::make_shared<SUSConsoleUI>();
    auto board = std::make_shared<SUSBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_FiveByFive() {
    auto ui = std::make_shared<FiveByFiveConsoleUI>();
    auto board = std::make_shared<FiveByFiveBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_Word() {
    auto ui = std::make_shared<WordConsoleUI>();
    auto board = std::make_shared<WordBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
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
            << "2. SUS Game\n"
            << "3. Four in a Row Game\n"
            << "4. 5 x 5 Tic Tac Toe\n"
            << "5. Word Tic-tac-toe\n"
            << "6. Misere Tic Tac Toe\n"
            << "7. Diamond Tic Tac Toe\n"
            << "8. 4 x 4 Tic-Tac-Toe\n"
            << "9. Pyramid Tic-Tac-Toe\n"
            << "10. Numerical Tic-Tac-Toe\n"
            << "11. Memory Tic-Tac-Toe\n"
            << "12. Infinity Tic-Tac-Toe\n"
            << "0. Exit\n"
            << "Choose a game: ";

        int choice;
        if (!(std::cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0) break;

        switch (choice) {
        case 1:
            play_xo();
            break;
        case 2:
            play_sus();
            break;
        case 3:
            play_fiar();
            break;
        case 4:
            play_FiveByFive();
            break;
        case 5:
            play_Word();
            break;
        case 6:
            play_misere();
            break;
        case 7:
            play_Diamond();
            break;
        case 8:
            play_fourxfour();
            break;
        case 9:
            play_pyramid();
            break;
        case 10 :
            play_numerical();
            break;
        case 11:
            play_memory();
            break;
        case 12:
            play_infinity();
            break;
        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}