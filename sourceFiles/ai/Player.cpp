#include "Player.h"

Player::Player(int startingMoney, size_t handindex, std::unique_ptr<DecisionPolicy> policy)
  : policy(std::move(policy)), money(startingMoney), handindex(handindex) {}

bool Player::canAct() const { return !folded && !allIn && money > 0; }

void Player::resetForHand() {
  bet = 0;
  totalBet = 0;
  folded = (money <= 0);
  allIn = false;
}

HandAction Player::play(size_t playerIndex,int pot,int currentBet,size_t totalPlayers,Street street,const Hand& hand,
std::vector<HandAction>& action){
  DecisionContext ctx = makeDecisionContext(playerIndex,pot,currentBet,totalPlayers,street,hand,action);

  const int moneyBefore = money;

  Decision decision = policy->decide(ctx);
  actDecision(decision);

  const int actualAmount = moneyBefore - money;

  return {playerIndex,decision.action, actualAmount,street,pot,currentBet-bet, moneyBefore};
}

void Player::actDecision(const Decision& decision) {
  Action a = decision.action;
  int value = decision.amount;

  switch(a){
    case Action::None : break;
    case Action::Fold :
      folded = true;
      break;
    case Action::Check :
      break;
    case Action::Allin :
      bet += money;
      money = 0;
      allIn = true;
      break;
    case Action::Call : 
      money -= value;
      bet += value;
      break;
    case Action::Raise : 
      money -= value;
      bet += value;
      break;
  }    
}


DecisionContext Player::makeDecisionContext(size_t playerIndex,int pot,int currentBet,size_t totalPlayers,Street street,
  const Hand& hand, const std::vector<HandAction>& history) const {
  DecisionContext ctx;

  ctx.playerIndex = playerIndex;
  ctx.money = money;
  ctx.totalBet = totalBet;

  ctx.pot = pot;
  ctx.currentBet = currentBet;
  ctx.toCall = currentBet - bet;
  ctx.totalPlayers = totalPlayers;
  ctx.street = street;

  ctx.holeCards = hand.getHoleCards();
  ctx.communityCards = hand.getCommCards();

  ctx.canPlay = canAct();
  ctx.actionHistory = history;

  return ctx;
}
