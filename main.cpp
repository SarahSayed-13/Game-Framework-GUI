#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "Memory_Game.h"
#include <iostream>

void play_xo() {
    auto ui = std::make_shared<XOConsoleUI>();
    auto board = std::make_shared<XOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_memory() {
    auto ui = std::make_shared<XOConsoleUI>();
    auto board = std::make_shared<MemoryBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();

    std::cout << "Real board:\n";
    ui->display_board_matrix(board->get_board_matrix());}

    

int main() {
     play_memory();
    return 0;
}