//#include "BoardGame_Framework.h"
//#include "XO_Game.h"
//#include"misere.h"
//#include"Numerical_Game.h"
//#include"Memory_Game.h"
//#include <iostream>
//using namespace std;
//void play_xo() {
//    auto ui = std::make_shared<XOConsoleUI>();
//    auto board = std::make_shared<XOBoard>();
//    auto players = ui->setup_players();
//
//    bgf::GameEngine<char> game(board, players, ui);
//    game.run();
//}
//void  play_memory() {
//    auto ui = make_shared<MemoryConsoleUI>();
//    auto board = std::make_shared<MemoryBoard>();
//    auto players = ui->setup_players();
//
//    bgf::GameEngine<char> game(board, players, ui);
//    game.run();
//}
//void play_numerical() {
//    auto board = std::make_shared<NumericalBoard>();
//    auto ui = std::make_shared<numericalConsoleUI>(board);
//    auto players = ui->setup_players();
//
//    bgf::GameEngine<int> game(board, players, ui);
//    game.run();
//}
//
//void  play_misere() {
//    auto ui = make_shared<MisereConsoleUI>();
//    auto board = std::make_shared<MisereBoard>();
//    auto players = ui->setup_players();
//
//    bgf::GameEngine<char> game(board, players, ui);
//    game.run();
//}
//
//int main() {
//    while (true) {
//        std::cout << "\n==============================\n"
//            << "   FCAI Board Games Menu\n"
//            << "==============================\n"
//            << "1. Classic X-O (3x3)\n"
//            << "2. Memory Tic-Tac-Toe\n"
//            << "3. Numerical Tic-Tac-Toe\n"
//            << "4. Misere Tic Tac Toe\n"
//            << "0. Exit\n"
//            << "Choose a game: ";
//
//        int choice;
//        if (!(std::cin >> choice)) {
//            cin.clear();
//            cin.ignore(numeric_limits<std::streamsize>::max(), '\n');
//            continue;
//        }
//
//        if (choice == 0) break;
//
//        switch (choice) {
//        case 1:
//            play_xo();
//            break;
//        case 2:
//            play_memory();
//            break;
//        case 3:
//            play_numerical();
//            break;
//        case 4:
//            play_misere();
//            break;
//        default:
//            std::cout << "Invalid choice. Try again.\n";
//            break;
//        }
//    }
//    return 0;
//}