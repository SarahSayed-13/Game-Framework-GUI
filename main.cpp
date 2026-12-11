#include "BoardGame_Framework.h"
#include "Infinity_Game.h"
#include "Memory_Game.h"
#include "Numerical Tic-Tac-Toe.h"
#include "PyramidTicTacToe.h"
<<<<<<< HEAD
#include "TicTacToe.h"
#include "XO_Game.h"
#include <iostream>
=======
#include "Diamond_Game.h"
#include "Misere_Game.h"
#include"TicTacToe.h"
#include "SUS_Game.h"
#include <iomanip>
#include <vector>
#include "FourInRow.h"
#include <memory>
>>>>>>> a3268fe (Add FourInRow Game)
#include <limits>
#include <memory>
#include <string>
using namespace std;

enum GameChoice {
    XO_GAME = 1,
    NUMERICAL_TIC_TAC_TOE = 2,
    MEMORY_GAME = 3,
    Infinity_GAME = 4,
<<<<<<< HEAD
    TIC_TAC_TOE = 5,
    PYRAMID_TIC_TAC_TOE = 6,
=======
    TIC_TAC_TOE= 5,
    PYRAMID_TIC_TAC_TOE=6,
    DIAMOND_GAME = 7,
    MISERE_GAME = 8,
    WORD_TIC_TAC_TOE = 9,
    FIVE_TIC_TAC_TOE = 10,
    SUS_GAME = 11,
    FourInRow_GAME = 12,
>>>>>>> a3268fe (Add FourInRow Game)
    EXIT = 0
};

void play_xo()
{
    auto ui = make_shared<XOConsoleUI>();
    auto board = make_shared<XOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_memory()
{
    auto ui = make_shared<XOConsoleUI>();
    auto board = make_shared<MemoryBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();

    cout << "Real board:\n";
    ui->display_board_matrix(board->get_board_matrix());
}

void play_numerical_tic_tac_toe()
{
    auto ui = make_shared<NumericalConsoleUI>();
    auto board = make_shared<NumericalBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<int> game(board, players, ui);
    game.run();
}
void play_infinity_game()
{
    auto ui = make_shared<InfinityUI>();
    auto board = make_shared<InfinityBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}
void play_pyramid_tic_tac_toe()
{
    auto ui = make_shared<Pyramid_Tic_Tac_Toe_ConsoleUI>();
    auto board = make_shared<Pyramid_Tic_Tac_Toe_Board>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_Tic_Tac_Toe()
{
    auto ui = make_shared<Tic_Tac_ToeConsoleUI>();
    auto board = make_shared<Tic_Tac_ToeBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

int main()
{
<<<<<<< HEAD
=======
    auto ui = std::make_shared<DiamondConsoleUI>();
    auto board = std::make_shared<DiamondBoard>();

    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);

    game.run();
}

void play_misere() {

    auto ui = std::make_shared<MisereConsoleUI>();
    auto board = std::make_shared<MisereBoard>();

    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);

    game.run();
}


void play_Word_Tic_Tac_Toe()
{
    auto ui = make_shared<Word_Tic_Tac_Toe_ConsoleUI>();
    auto board =make_shared<Word_Tic_Tac_Toe>();
    auto players =ui->setup_players();

    bgf::GameEngine<char> game(board,players,ui);

    game.run();
}


void play_5x5_Tic_Tac_Toe()
{
    auto ui = make_shared<Tic_Tac_Toe_ConsoleUI>();
    auto board = make_shared<Tic_Tac_Toe>();
    auto players = ui ->setup_players();

    bgf::GameEngine<char> game(board, players, ui);

    game.run();
}
void play_SUS_Game() {
    auto ui = std::make_shared<SUSConsoleUI>();
    auto board = std::make_shared<SUSBoard>();

    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);

    game.run();
}

void play_FourInRow() {
    auto ui = std::make_shared<FourInARowConsoleUI>();
    auto board = std::make_shared<FourInARowBoard>();

    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);

    game.run();
}

int main() {
>>>>>>> a3268fe (Add FourInRow Game)
    while (true) {
        cout << "\n=====================================================\n";
        cout << " Welcome to the Board Game Framework \n";
        cout << "=====================================================\n";
<<<<<<< HEAD
        cout << "1. Classic X-o\n";
        cout << "2. Numerical Tic-Tac-Toe\n";
        cout << "3. Memory Tic-Tac-Toe\n";
        cout << "4. Infinity Tic-Tac-Toe\n";
        cout << "5. 4x4 Tic_Tac_Toe\n";
        cout << "6. Pyramid_Tic_Tac_Toe\n";
        cout << "0. Exit\n";
=======
        cout << "1.  Classic X-o\n";
        cout << "2.  Numerical Tic-Tac-Toe\n";
        cout << "3.  Memory Tic-Tac-Toe\n";
        cout << "4.  Infinity Tic-Tac-Toe\n";
        cout<<  "5.  4x4 Tic_Tac_Toe\n";
        cout<<  "6.  Pyramid_Tic_Tac_Toe\n";
        cout << "7.  Diamond Tic-Tac-Toe\n";
        cout << "8.  Misere Tic-Tac-Toe\n";
        cout << "9.  Word Tic-Tac-Toe\n";
        cout << "10. 5x5 Tic-Tac-Toe\n";
        cout << "11. SUS Game\n";
        cout << "12. Four In A Row\n";
        cout << "0.  Exit\n"; 
>>>>>>> a3268fe (Add FourInRow Game)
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

<<<<<<< HEAD
        default:
            cout << "Invalid choice. Please select a valid option.\n";
=======
            case MISERE_GAME:
                play_misere();
                break;

            case GameChoice::WORD_TIC_TAC_TOE:
            {
                play_Word_Tic_Tac_Toe();
                break;
            }

            case GameChoice::FIVE_TIC_TAC_TOE:
            {
                play_5x5_Tic_Tac_Toe();
                break;
            }
            
            case GameChoice::SUS_GAME:
            {
                play_SUS_Game();
                break;
            }
            
           case GameChoice::FourInRow_GAME:
            {
            play_FourInRow();
            break; 
            }
 
            case GameChoice::EXIT: 
                cout << "Exiting the program.\n";
                return 0;

            default:
                cout << "Invalid choice. Please select a valid option.\n";
>>>>>>> a3268fe (Add FourInRow Game)
        }
    }
}
