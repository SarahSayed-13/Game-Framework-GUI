#pragma once
#include"BoardGame_Framework.h"
using namespace bgf;
using namespace std;
class NumericalAIPlayer:public Player<int>
{
    private:
    int opponent_symbol() const;
    int minimax(Board<int>& sim_board, int depth, bool is_maximizing) const;

  public:
  NumericalAIPlayer (string name , int Symbol);
    optional<Move<int>>choose_move()override ;
        
       
};