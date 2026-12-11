#include "Infinity_Game.h"
using namespace std;

InfinityBoard::InfinityBoard()
    : bgf::Board<char>(3, 3, ' ')
{}

bool InfinityBoard::update_board(const bgf::Move<char> &move)
{
    int r = move.get_x();
    int c = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(r, c) || board[r][c] != ' ') {
        return false;
    }

    if (sym == 'X') {
        if (x_count == 3) {
            board[x_r[0]][x_c[0]] = ' ';
            x_r[0] = x_r[1];
            x_c[0] = x_c[1];
            x_r[1] = x_r[2];
            x_c[1] = x_c[2];
            x_count = 2;
        }
        x_r[x_count] = r;
        x_c[x_count] = c;
        x_count++;
    } else {
        if (o_count == 3) {
            board[o_r[0]][o_c[0]] = ' ';
            o_r[0] = o_r[1];
            o_c[0] = o_c[1];
            o_r[1] = o_r[2];
            o_c[1] = o_c[2];
            o_count = 2;
        }
        o_r[o_count] = r;
        o_c[o_count] = c;
        o_count++;
    }

    board[r][c] = sym;
    n_moves++;
    return true;
}

bool InfinityBoard::is_win(const bgf::Player<char> &player) const
{
    char s = player.get_symbol();
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == s && board[i][1] == s && board[i][2] == s)
            return true;
        if (board[0][i] == s && board[1][i] == s && board[2][i] == s)
            return true;
    }
    if (board[0][0] == s && board[1][1] == s && board[2][2] == s)
        return true;
    if (board[0][2] == s && board[1][1] == s && board[2][0] == s)
        return true;
    return false;
}

bool InfinityBoard::is_draw(const bgf::Player<char> &player) const
{
    return false;
}

vector<bgf::Move<char>> InfinityBoard::get_valid_moves(char symbol) const
{
    vector<bgf::Move<char>> moves;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == ' ') {
                moves.push_back(bgf::Move<char>(i, j, symbol));
            }
        }
    }
    return moves;
}

// واجهة المستخدم (UI)

InfinityUI::InfinityUI()
    : bgf::ConsoleUI<char>(3)
{}

array<shared_ptr<bgf::Player<char>>, 2> InfinityUI::setup_players()
{
    string name1 = prompt_player_name("Player X");
    bgf::PlayerType type1 = prompt_player_type("Player X");
    shared_ptr<bgf::Player<char>> p1 = (type1 == bgf::PlayerType::HUMAN)
                                           ? make_shared<bgf::Player<char>>(name1,
                                                                            'X',
                                                                            bgf::PlayerType::HUMAN)
                                           : make_shared<bgf::RandomPlayer<char>>(name1, 'X');

    string name2 = prompt_player_name("Player O");
    bgf::PlayerType type2 = prompt_player_type("Player O");
    shared_ptr<bgf::Player<char>> p2 = (type2 == bgf::PlayerType::HUMAN)
                                           ? make_shared<bgf::Player<char>>(name2,
                                                                            'O',
                                                                            bgf::PlayerType::HUMAN)
                                           : make_shared<bgf::RandomPlayer<char>>(name2, 'O');

    return {p1, p2};
}

optional<bgf::Move<char>> InfinityUI::get_human_move(const bgf::Player<char> &player)
{
    int r, c;
    cout << player.get_name() << " (" << player.get_symbol() << "), enter row and col (0-2): ";
    if (!(cin >> r >> c)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return nullopt;
    }
    return bgf::Move<char>(r, c, player.get_symbol());
}