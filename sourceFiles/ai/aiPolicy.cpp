#include "aiPolicy.h"
#include "MonteCarlo/BestHands.h"
#include "MonteCarlo/expected.h"

#include <algorithm>
#include <cmath>

std::vector<Card> boardAtStreet(const std::vector<Card>& communityCards,Street street) {
  size_t count = 0;

  switch (street) {
    case Street::PreFlop: count = 0; break;
    case Street::Flop:    count = 3; break;
    case Street::Turn:    count = 4; break;
    case Street::River:   count = 5; break;
    default:              count = 5; break;
  }

  count = std::min(count, communityCards.size());

  return {communityCards.begin(),communityCards.begin() + count};
}

Decision AIPolicy::decide(const DecisionContext& context) {
  playerIndex = context.playerIndex;
  actionHistory = context.actionHistory;
  return selectAction(context);
}

double AIPolicy::getStrength(const RevealedHand& revealed,Street street) const {
  const auto board = boardAtStreet(revealed.hand.getCommCards(),street);

  Hand currentHand(revealed.hand.getHoleCards(),board);

  auto possibleHands = getPossibleHands(currentHand);
  possibleHands = sortPossibleHands(possibleHands, board);

  return getHandWeight(revealed.hand.getHoleCards(),possibleHands);
}


Decision AIPolicy::selectAction(const DecisionContext& context) {
  return evaluate(context);
}

std::vector<double> AIPolicy::getWeights(const DecisionContext& context) const {
  std::vector<double> weights;
  weights.reserve(context.totalPlayers - 1);

  for (size_t i = 0; i < context.totalPlayers; i++) {
    if (i == context.playerIndex) {
      continue;
    }

    auto it = opponents.find(i);

    weights.push_back(
      it != opponents.end() ? it->second.handWeight : 0.5
    );
  }

  return weights;
}

double AIPolicy::evaluateCall(const DecisionContext& context) {
  const int callAmount = std::min(context.toCall, context.money);

  const auto result = expectedReturn(
    context.totalPlayers,
    Hand(context.holeCards, context.communityCards),
    context.pot,
    callAmount,
    context.totalBet,
    getWeights(context)
  );

  return result.value;
}

double AIPolicy::evaluateRaise(const DecisionContext& context, int raiseAmount) {
  const auto weights = getWeights(context);

  const double probability = expectedReturn(
    context.totalPlayers,
    Hand(context.holeCards, context.communityCards),
    context.pot,
    context.toCall,
    context.totalBet,
    weights
  ).equity;

  auto strongWeights = weights;
  for (auto& weight : strongWeights) {
    weight = std::min(1.0, weight * 1.5);
  }

  const double pStrong = expectedReturn(
    context.totalPlayers,
    Hand(context.holeCards, context.communityCards),
    context.pot,
    context.toCall,
    context.totalBet,
    strongWeights
  ).equity;

  double foldBase = 0.5;

  if (!opponents.empty()) {
    foldBase = 0.0;

    for (const auto& [index, model] : opponents) {
      foldBase += model.foldAlpha /
        (model.foldAlpha + model.foldBeta);
    }

    foldBase /= opponents.size();
  }

  return expectedRaise(
    probability,
    pStrong,
    context.pot,
    context.toCall,
    raiseAmount,
    context.totalPlayers - 1,
    foldBase
  );
}

Decision AIPolicy::evaluate(const DecisionContext& context) {
  if (!context.canPlay) return {Action::None, 0};

  Decision bestAction{Action::Fold, 0};
  double bestEV = 0.0;

  if (context.toCall == 0) {
    bestAction = {Action::Check, 0};
    bestEV = std::max(0.0, evaluateCall(context));
  } else {
    const double callEV = evaluateCall(context);

    if (callEV > bestEV) {
      bestEV = callEV;

      if (context.money <= context.toCall) {
        bestAction = {Action::Allin, 0};
      } else {
        bestAction = {Action::Call, context.toCall};
      }
    }
  }

  if (context.money <= context.toCall) {
    return bestAction;
  }

  const std::vector<double> raiseSizes = {
    0.1, 0.2, 0.3, 0.4,
    0.5, 0.65, 0.8,
    1.0, 1.25, 1.5,
    2.0, 2.5, 3.0, 4.0
  };

  for (double size : raiseSizes) {
    const int raiseIncrement = std::max(1,static_cast<int>(std::round(context.pot * size)));

    const int totalAmount = context.toCall + raiseIncrement;
    if (totalAmount >= context.money) continue;

    const double raiseEV = evaluateRaise(context,raiseIncrement);

    if (raiseEV > bestEV) {
      bestEV = raiseEV;
      bestAction = {Action::Raise, totalAmount};
    }
  }

  const int allinIncrement = context.money - context.toCall;

  const double allinEV = evaluateRaise(context,allinIncrement);

  if (allinEV > bestEV) {
    bestEV = allinEV;
    bestAction = {Action::Allin, 0};
  }

  return bestAction;
}

void AIPolicy::revealHands(size_t playerIndex,const std::vector<RevealedHand>& hands) {
  for (const auto& hand : hands) {
    if (hand.playerIndex == playerIndex) continue;
    updateOpponentModel(hand.playerIndex, hand);
  }
  actionHistory.clear();
}

void AIPolicy::updateOpponentModel(size_t opponentIndex,const RevealedHand& hand) {
  auto& model = opponents[opponentIndex];

  constexpr double WEAK_THRESHOLD = 0.3;
  constexpr double STRONG_THRESHOLD = 0.7;

  for (const auto& action : actionHistory) {
    if (action.playerIndex != opponentIndex) continue;
    if (action.street == Street::PreFlop) continue;

    const double strength = getStrength(hand, action.street);

    const bool weak = strength < WEAK_THRESHOLD;
    const bool strong = strength > STRONG_THRESHOLD;

    if (action.toCall > 0) {
      if (action.action == Action::Fold) {
        model.foldAlpha += 1.0;
      } else if (
        action.action == Action::Call || action.action == Action::Raise || action.action == Action::Allin
      ) {
        model.foldBeta += 1.0;
      }
    }


    if (action.action == Action::Raise || action.action == Action::Allin) {
      if (weak) {
        model.bluffAlpha += 1.0;
      } else if (strong) {
        model.bluffBeta += 1.0;
      }
    }

    if (strong && action.toCall > 0) {
      if (
        action.action == Action::Call ||
        action.action == Action::Fold
      ) {
        model.fearAlpha += 1.0;
      } else if (
        action.action == Action::Raise ||
        action.action == Action::Allin
      ) {
        model.fearBeta += 1.0;
      }
    }
  }
}