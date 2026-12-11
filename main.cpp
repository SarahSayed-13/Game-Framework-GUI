#include <iostream>
#include "XO_Game.h"
#include "Numerical Tic-Tac-Toe.h"
#include "Memory_Game.h"
#include "Infinity_Game.h"
#include "BoardGame_Framework.h"
#include "PyramidTicTacToe.h"
#include"TicTacToe.h"
#include <memory>
#include <limits>
#include <string>
using namespace std;

enum GameChoice {
    XO_GAME = 1,
    NUMERICAL_TIC_TAC_TOE = 2,
    MEMORY_GAME = 3,
    Infinity_GAME = 4,
    TIC_TAC_TOE= 5,
    PYRAMID_TIC_TAC_TOE=6,
    EXIT = 0
};

void play_xo(){
    auto ui = make_shared<XOConsoleUI>();
    auto board = make_shared<XOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_memory() {
    auto ui = make_shared<XOConsoleUI>();
    auto board = make_shared<MemoryBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();

    cout << "Real board:\n";
    ui->display_board_matrix(board->get_board_matrix());
}

void play_numerical_tic_tac_toe() {
    auto ui = make_shared<NumericalConsoleUI>();
    auto board = make_shared<NumericalBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<int> game(board, players, ui);
    game.run();
}
void play_infinity_game() {

auto ui = make_shared<InfinityUI>();
auto board = make_shared<InfinityBoard>();
auto players = ui->setup_players();

bgf::GameEngine<char> engine(board, players, ui);
engine.run();
}
void play_pyramid_tic_tac_toe() {
    auto ui = make_shared<Pyramid_Tic_Tac_Toe_ConsoleUI>();
    auto board = make_shared<Pyramid_Tic_Tac_Toe_Board>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_Tic_Tac_Toe(){
    auto ui = make_shared<Tic_Tac_ToeConsoleUI>();
    auto board = make_shared<Tic_Tac_ToeBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}


int main() {
    while (true) {
        cout << "\n=====================================================\n";
        cout << " Welcome to the Board Game Framework \n";
        cout << "=====================================================\n";
        cout << "1. Classic X-o\n";
        cout << "2. Numerical Tic-Tac-Toe\n";
        cout << "3. Memory Tic-Tac-Toe\n";
        cout << "4. Infinity Tic-Tac-Toe\n";
        cout<<  "5. 4x4 Tic_Tac_Toe\n";
        cout<<  "6. Pyramid_Tic_Tac_Toe\n";
        cout << "0. Exit\n"; 
        cout << "Choose a game : ";

        int choice;
        if (!(cin >> choice)) {
           cin.clear();
           cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }
        
        switch (choice) {
            case XO_GAME:
                play_xo();
                break;

            case NUMERICAL_TIC_TAC_TOE:
                play_numerical_tic_tac_toe();
                break;

            case MEMORY_GAME:
                play_memory();
                break;

            case Infinity_GAME:
                play_infinity_game();
                break;

            case PYRAMID_TIC_TAC_TOE:
             play_pyramid_tic_tac_toe();
             break;

             case TIC_TAC_TOE:
             play_Tic_Tac_Toe();
             break;

            case EXIT:
                cout << "Exiting the program.\n";
                return 0;

            default:
                cout << "Invalid choice. Please select a valid option.\n";
        }
    }
}