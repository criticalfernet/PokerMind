#pragma once

#include "decisionPolicy.h"
#include <memory>

class Player {
public:
  std::unique_ptr<DecisionPolicy> policy;

  int money = 0;
  int bet = 0;
  int totalBet = 0;

  size_t handindex = static_cast<size_t>(-1);
  bool folded = false;
  bool allIn = false;

  Player(int startingMoney, size_t handindex, std::unique_ptr<DecisionPolicy> policy);
  bool canAct() const;
  void resetForHand();
  void actDecision(const Decision& decision);
  
  DecisionContext makeDecisionContext(size_t playerIndex,int pot,int currentBet,size_t totalPlayers,Street street,
  const Hand& hand, const std::vector<HandAction>& history) const;

  HandAction play(size_t playerIndex,int pot,int currentBet,size_t totalPlayers,Street street,const Hand& hand, std::vector<HandAction>& action);
};