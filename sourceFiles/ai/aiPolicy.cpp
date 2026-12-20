#include "aiPolicy.h"
#include "MonteCarlo/expected.h"

#include <algorithm>
#include <cmath>

Decision AIPolicy::decide(const DecisionContext& context) {
  return selectAction(context);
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

  const std::vector<double> raiseSizes = {0.5, 1.0, 2.0};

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
}

void AIPolicy::updateOpponentModel(size_t opponentIndex,const RevealedHand& hand){
  return;
}