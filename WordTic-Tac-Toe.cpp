#include "WordTic-Tac-Toe.h"
#include <fstream>
#include <random>
#include <algorithm>

Word_Tic_Tac_Toe::Word_Tic_Tac_Toe():Board(3,3,BLANK) {}

bool Word_Tic_Tac_Toe::update_board(const Move<char> & move)
{
    int x=move.get_x();
    int y=move.get_y();

    int sym=move.get_symbol();

    if(n_moves >9 || !in_bounds(x,y) || board[x][y]!=BLANK) return false;

    board[x][y]=sym;
    n_moves++;
    return true;
}

bool Word_Tic_Tac_Toe::undo_move(const Move<char> & move)
{
    int x=move.get_x();
    int y=move.get_y();

    if(n_moves<=0 || !in_bounds(x,y) || board[x][y]==BLANK) return false;

    board[x][y]=BLANK;
    n_moves--;
    return true;
}

vector<string> Word_Tic_Tac_Toe::get_dic(const string &filename) const
{
    vector<string> words;

    fstream MyFile(filename, ios::in);
    string word;
    if(MyFile.is_open())
    {
        while(getline(MyFile,word))
        {
            words.push_back(word);
        }
        MyFile.close();
    }
    return words;
}

vector<string> Word_Tic_Tac_Toe::get_all_words_in_board(const Board<char> &board) const
{
    vector<string> all_words;

    for(int i=0;i<rows;i++)
    {
        if( (board.get_cell(i,0)!=BLANK) && (board.get_cell(i,1)!=BLANK) && (board.get_cell(i,2)!=BLANK) )
        {
            all_words.push_back(string(1,board.get_cell(i,0))+string(1,board.get_cell(i,1))+string(1,board.get_cell(i,2)));
        }
    }

    for(int i=0;i<columns;i++)
    {
        if( (board.get_cell(0,i)!=BLANK) && (board.get_cell(1,i)!=BLANK) && (board.get_cell(2,i)!=BLANK) )
        {
            all_words.push_back (string(1,board.get_cell(0,i))+string(1,board.get_cell(1,i))+string(1,board.get_cell(2,i)));
        }
    }

    if( (board.get_cell(0,0)!=BLANK) && (board.get_cell(1,1)!=BLANK) && (board.get_cell(2,2)!=BLANK) )
    {
        all_words.push_back(string(1,board.get_cell(0,0))+string(1,board.get_cell(1,1))+string(1,board.get_cell(2,2)));
    }

    if( (board.get_cell(0,2)!=BLANK) && (board.get_cell(1,1)!=BLANK) && (board.get_cell(2,0)!=BLANK) )
    {
        all_words.push_back(string(1,board.get_cell(0,2))+string(1,board.get_cell(1,1))+string(1,board.get_cell(2,0)));
    }

    return all_words;
}

bool Word_Tic_Tac_Toe::found_in_dic(vector<string> &all_words_in_dic,vector<string> & all_words_in_board) const
{
    for(int i=0;i<all_words_in_board.size();i++)
    {
        for(int j=0;j<all_words_in_dic.size();j++)
        {
            if(all_words_in_board[i] == all_words_in_dic[j]) return true;
        }
    }
    return false;
}

bool Word_Tic_Tac_Toe::is_win(const Player<char> &player) const
{
    vector<string> dic= get_dic("dic.txt");
    vector<string> curr_words = get_all_words_in_board(*this);

    if(found_in_dic(dic,curr_words)) return true;
    return false;
}

bool Word_Tic_Tac_Toe::is_lose(const Player<char> &player) const
{
    return false;
}
bool Word_Tic_Tac_Toe::is_draw(const Player<char> &player) const
{
    return (n_moves == 9 && !is_win(player));
}

unique_ptr<Board<char>> Word_Tic_Tac_Toe::clone() const
{
    return make_unique<Word_Tic_Tac_Toe>(*this);
}

vector<Move<char>> Word_Tic_Tac_Toe::get_valid_moves(char symbol) const
{
    vector<Move<char>> moves;

    if(n_moves>=9) return moves;
    moves.reserve(9-n_moves);

    for(int i=0;i<rows;i++)
    {
        for(int j=0;j<columns;j++)
        {
            if(board[i][j] ==BLANK)
            {
                for(char c='A' ;c<='Z';c++) moves.emplace_back(i,j,c);
            }
        }
    }

    return moves;
}
//=========================================Word-Tic-Tac-Toe-AI======================================================================
Word_Tic_Tac_Toe_AI::Word_Tic_Tac_Toe_AI(string name) : Player<char>(move(name), ' ', PlayerType::AI)
{
    load_dictionary("dic.txt");
}

void Word_Tic_Tac_Toe_AI::load_dictionary(const string& filename)
{
    ifstream file(filename);
    string word;
    while (getline(file, word))
    {
        word.erase(remove(word.begin(), word.end(), '\r'), word.end());
        for (char& c : word) c = toupper(c);
        if (word.size() == 3) dictionary.insert(word);
    }
}

bool Word_Tic_Tac_Toe_AI::has_word(const Board<char>& b) const
{
    int lines[8][3][2] = {
        {{0,0},{0,1},{0,2}}, {{1,0},{1,1},{1,2}}, {{2,0},{2,1},{2,2}},
        {{0,0},{1,0},{2,0}}, {{0,1},{1,1},{2,1}}, {{0,2},{1,2},{2,2}},
        {{0,0},{1,1},{2,2}}, {{0,2},{1,1},{2,0}}
    };

    for (auto& line : lines)
    {
        char a = b.get_cell(line[0][0], line[0][1]);
        char c = b.get_cell(line[1][0], line[1][1]);
        char d = b.get_cell(line[2][0], line[2][1]);

        if (a == ' ' || c == ' ' || d == ' ') continue;

        string word = {a, c, d};
        if (dictionary.count(word)) return true;
    }
    return false;
}

optional<Move<char>> Word_Tic_Tac_Toe_AI::choose_move()
{
    const Board<char>* board = this->get_board_ptr();
    if (!board) return nullopt;

    unique_ptr<Board<char>> sim = board->clone();
    if (!sim) return nullopt;

    vector<Move<char>> candidates = sim->get_valid_moves(this->symbol);
    if (candidates.empty()) return nullopt;

    for (const auto& m : candidates)
    {
        sim->update_board(m);
        bool wins = has_word(*sim);
        sim->undo_move(m);

        if (wins) return m;
    }

    vector<Move<char>> safe_moves;

    for (const auto& m : candidates)
    {
        sim->update_board(m);

        bool opponent_can_win = false;
        for (const auto& reply : sim->get_valid_moves(this->symbol))
        {
            sim->update_board(reply);
            if (has_word(*sim)) opponent_can_win = true;
            sim->undo_move(reply);

            if (opponent_can_win) break;
        }

        sim->undo_move(m);

        if (!opponent_can_win) safe_moves.push_back(m);
    }

    static mt19937 rng(random_device{}());
    vector<Move<char>>& pool = safe_moves.empty() ? candidates : safe_moves;

    uniform_int_distribution<int> dist(0, pool.size() - 1);
    return pool[dist(rng)];
}
//==========================================Word-Tic-Tac-Toe-ConsoleUI==============================================================

Word_Tic_Tac_Toe_ConsoleUI::Word_Tic_Tac_Toe_ConsoleUI(): ConsoleUI<char> (3) {}

array<shared_ptr<Player<char>>,2> Word_Tic_Tac_Toe_ConsoleUI::setup_players()
{
    auto create_player = [this] (const string& label) ->shared_ptr<Player<char>>
    {
        string name = prompt_player_name(label);
        PlayerType type = prompt_player_type(label);

        switch(type)
        {
        case PlayerType::RANDOM: return make_shared<RandomPlayer<char>> (name,' ');
        case PlayerType::AI: return make_shared<Word_Tic_Tac_Toe_AI> (name);
        case PlayerType::HUMAN: return make_shared<Player<char>> (name,' ',PlayerType::HUMAN);
        default: return make_shared<Player<char>> (name,' ',PlayerType::HUMAN);
        }
    };

    return { create_player("Player 1"), create_player("Player 2")};
}

optional<Move<char>> Word_Tic_Tac_Toe_ConsoleUI::get_human_move(const Player<char> &player)
{
    int x,y;
    char c;
    cout<<'\n' <<player.get_name() <<" enter x and y (0 to 2) , and capital char : ";

    while(true)
    {
        if(cin>>x>>y>>c && x>=0 && x<=2 && y>=0 && y<=2) break;

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(),'\n');
        cout << "Invalid input. Please enter your two numbers between 0 and 2, and capital char : ";
    }

    return Move<char>(x,y,toupper(c));
}