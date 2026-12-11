#include "5x5Tic-Tac-Toe.h"
using namespace std;

Tic_Tac_Toe::Tic_Tac_Toe():Board(5,5,BLANK) {}

bool Tic_Tac_Toe::update_board(const Move<char>& move)
{
    int x =move.get_x();
    int y =move.get_y();
    int sym = move.get_symbol();

    if(n_moves>= 24 || !in_bounds(x,y) || board[x][y] != BLANK) return false;

    board[x][y]= sym;
    n_moves++;
    return true;
}


bool Tic_Tac_Toe::undo_move(const Move<char> &move)
{
    int x=move.get_x();
    int y=move.get_y();

    if( n_moves<=0 || !in_bounds(x,y) || board[x][y] == BLANK ) return false;

    board[x][y]= BLANK;

    n_moves--;
    return true;

}


int Tic_Tac_Toe::CountSequences(const Board<char> &board, char symbol) const
{
    int SequenceSymbol=0;

    // Calculate Sequence Horizontally
    for(int i=0;i<rows;i++)
    {
        for(int j=0;j<=2;j++) // avoid out of bounds
        {
            if(board.get_cell(i,j) == symbol && board.get_cell(i,j+1) == symbol && board.get_cell(i,j+2) == symbol) SequenceSymbol++;
        }
    }

    // Calculate Sequence Vertically

    for(int i=0;i<columns ;i++)
    {
        for(int j=0;j<=2;j++)
        {
            if(board.get_cell(j,i) == symbol && board.get_cell(j+1,i) == symbol && board.get_cell(j+2,i) == symbol) SequenceSymbol++;
        }
    }

    // Calculate Sequence in Main Diagonal

    for(int i=0;i<=2;i++)
    {
        for(int j=0;j<=2;j++)
        {
            if(board.get_cell(i,j) == symbol && board.get_cell(i+1,j+1) == symbol && board.get_cell(i+2,j+2) == symbol) SequenceSymbol++;
        }
    }

    // Calculate Sequence in Inverse Diagonal

    for(int i=0;i<=2;i++)
    {
        for(int j=2;j<columns;j++)
        {
            if(board.get_cell(i,j) == symbol && board.get_cell(i+1,j-1) == symbol && board.get_cell(i+2,j-2) == symbol) SequenceSymbol++;
        }
    }

    return SequenceSymbol;
}

unique_ptr<Board<char>> Tic_Tac_Toe::clone() const
{
    return make_unique<Tic_Tac_Toe>(*this);
}

bool Tic_Tac_Toe::is_win(const Player<char> &player) const
{
    if(n_moves < 24) return false;

    char CurrentPlayerSymbol = player.get_symbol();
    char OpponentPlayerSymbol = (player.get_symbol() == 'O') ? 'X':'O';

    return CountSequences(*this,CurrentPlayerSymbol) > CountSequences(*this,OpponentPlayerSymbol) ;
}

bool Tic_Tac_Toe::is_lose(const Player<char> &player) const
{
    if(n_moves < 24) return false;

    char CurrentPlayerSymbol = player.get_symbol();
    char OpponentPlayerSymbol = (player.get_symbol() == 'O') ? 'X':'O';

    return CountSequences(*this,CurrentPlayerSymbol) < CountSequences(*this,OpponentPlayerSymbol) ;
}

bool Tic_Tac_Toe::is_draw(const Player<char> &player) const
{
    if(n_moves < 24) return false;

    char CurrentPlayerSymbol = player.get_symbol();
    char OpponentPlayerSymbol = (player.get_symbol() == 'O') ? 'X':'O';

    return CountSequences(*this,CurrentPlayerSymbol) == CountSequences(*this,OpponentPlayerSymbol) ;
}


vector<Move<char>> Tic_Tac_Toe::get_valid_moves(char symbol) const
{
    vector<Move<char>> moves;
    if(n_moves >= 24) return moves;

    moves.reserve(24-n_moves);
    for(int i=0;i<rows;i++)
    {
        for(int j=0;j<columns;j++)
        {
            if(board[i][j] == BLANK) moves.emplace_back(i,j,symbol);
        }
    }
    return moves;
}



//=============================================AI-TIC-TAC-TOE==============================================================
Tic_Tac_Toe_AI::Tic_Tac_Toe_AI(string name, char symbol) :Player<char> (move(name), symbol, PlayerType::AI) {}

char Tic_Tac_Toe_AI::opponent_symbol() const
{
    return (this->symbol == 'O')? 'X':'O';
}


int Tic_Tac_Toe_AI::minimax(Board<char>& sim_board,int depth,bool is_maximizing) const
{
    Player<char> self_probe(this->name, this->symbol, PlayerType::AI);

    Player<char> opp_probe("Opponent", opponent_symbol(), PlayerType::HUMAN);

    if (sim_board.is_win(self_probe)) return 1000 - depth;

    if (sim_board.is_lose(self_probe)) return -1000 + depth;

    if (sim_board.is_draw(self_probe)) return 0;

    const Tic_Tac_Toe* game_board = dynamic_cast<const Tic_Tac_Toe*>(&sim_board);

    if (game_board == nullptr) return 0;

    int evaluation = game_board->CountSequences(sim_board, this->symbol) - game_board->CountSequences(sim_board, opponent_symbol());

    if (depth >= 3) return evaluation;

    if (is_maximizing)
    {
        int best_score = std::numeric_limits<int>::min();

        for (const auto& move :sim_board.get_valid_moves(this->symbol))
        {
            if (!sim_board.update_board(move)) continue;

            int score = minimax(sim_board, depth + 1, false);

            sim_board.undo_move(move);

            best_score = std::max(best_score, score);
        }

        return best_score;
    }
    else
    {
        int best_score = std::numeric_limits<int>::max();

        for (const auto& move : sim_board.get_valid_moves(opponent_symbol()))
        {
            if (!sim_board.update_board(move)) continue;

            int score = minimax(sim_board, depth + 1, true);

            sim_board.undo_move(move);

            best_score = std::min(best_score, score);
        }

        return best_score;
    }
}


optional<Move<char>> Tic_Tac_Toe_AI::choose_move()
{
    const Board<char>* board = this->get_board_ptr();
    if(!board) return nullopt;

    unique_ptr<Board<char>> sim_board = board ->clone();

    if(!sim_board) return nullopt;

    vector<Move<char>> candidates = sim_board->get_valid_moves(this->symbol);
    if(candidates.empty()) return nullopt;

    int best_score= numeric_limits<int>::min();
    optional<Move<char>> best_move = nullopt;

    for(const auto&move:candidates)
    {
        sim_board->update_board(move);
        int score = minimax(*sim_board, 0, false);
        sim_board->undo_move(move);

        if(score > best_score)
        {
            best_score = score;
            best_move= move;
        }
    }
    return best_move;
}





//=============================================CONSOLE-UI-TIC-TAC-TOE==============================================================

Tic_Tac_Toe_ConsoleUI::Tic_Tac_Toe_ConsoleUI(): ConsoleUI<char>(3) {}

array<shared_ptr<Player<char>>,2> Tic_Tac_Toe_ConsoleUI::setup_players()
{
    auto create_player = [this] (const string& label , char symbol) -> shared_ptr<Player<char>>
    {
        string name =prompt_player_name(label);
        PlayerType type = prompt_player_type(label);

        switch(type)
        {
        case PlayerType::RANDOM: return make_shared<RandomPlayer<char>> (name, symbol);
        case PlayerType::AI: return make_shared<Tic_Tac_Toe_AI> (name, symbol);
        case PlayerType::HUMAN: return make_shared<Player<char>> (name, symbol,PlayerType::HUMAN);
        default: return make_shared<Player<char>> (name, symbol, PlayerType::HUMAN);
        }
    };

    return { create_player("Player X",'X') , create_player("Player O",'O')};
}


optional<Move<char>> Tic_Tac_Toe_ConsoleUI::get_human_move(const Player<char> &player)
{
    int x,y;
    cout << "\n" << player.get_name() << " (" << player.get_symbol()<< "), enter x and y (0 to 4): ";

    while(true)
    {
        if(cin>>x>>y && x>=0 && x<=4 && y>=0 && y<=4) break;

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Please enter two numbers between 0 and 4: ";
    }

    return Move<char>(x,y,player.get_symbol());
}