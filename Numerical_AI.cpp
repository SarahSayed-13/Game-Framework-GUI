#include"Numerical_AI.h"
#include <algorithm>
#include <iostream>
#include <limits>
int NumericalAIPlayer::opponent_symbol() const
{
    return (this->symbol == 1) ? 2 : 1;
}

int NumericalAIPlayer::minimax(Board<int> &sim_board, int depth, bool is_maximizing) const
{
    Player<int>Ai(this->name , this->symbol , PlayerType::AI);
     if (sim_board.is_win(Ai))
     {
        if(is_maximizing)
        {
        return depth-10;
        }
      return 10-depth;
     }
     if(sim_board.is_draw(Ai))
     {
          return 0;
     }
     if(depth>=5)
     {
        return 0;
     }
     if (is_maximizing) {
        int best_score = numeric_limits<int>::min();
        for (const auto& move : sim_board.get_valid_moves(this->symbol)) {
            sim_board.update_board(move);
            best_score = max(best_score, minimax(sim_board, depth + 1, false));
            sim_board.undo_move(move);
        }
        return best_score;
    }
    else {
        int best_score = numeric_limits<int>::max();
        for (const auto& move : sim_board.get_valid_moves(opponent_symbol())) {
            sim_board.update_board(move);
            best_score = min(best_score, minimax(sim_board, depth + 1, true));
            sim_board.undo_move(move);
        }
        return best_score;
    }
    
}

NumericalAIPlayer::NumericalAIPlayer(string name, int Symbol) : Player<int>(move(name), Symbol, PlayerType::AI)
{ 

}

optional<Move<int>> NumericalAIPlayer::choose_move()
{
      const Board<int>* board = this->get_board_ptr();
    if (!board) return nullopt;

    unique_ptr<bgf::Board<int>> sim_board = board->clone();
    if (!sim_board) return nullopt;

    std::vector<bgf::Move<int>> candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) return nullopt;

    int best_score = numeric_limits<int>::min();
    optional<bgf::Move<int>> best_move = nullopt;

    for (const auto& move : candidates) {
        sim_board->update_board(move);
        int score = minimax(*sim_board, 0, false);
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}
