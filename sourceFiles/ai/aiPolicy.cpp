#include "aiPolicy.h"
#include "MonteCarlo/BestHands.h"
#include "MonteCarlo/expected.h"

#include <algorithm>
#include <cmath>
#include <iostream>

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
  auto candidates = evaluate(context);

  if (candidates.empty()) {
    return {Action::None, 0};
  }

  constexpr double TOLERANCE = 0.15;

  const double bestEV = std::max_element(
    candidates.begin(),
    candidates.end(),
    [](const auto& a, const auto& b) {
      return a.expectedValue < b.expectedValue;
    }
  )->expectedValue;

  const double threshold =
    bestEV - TOLERANCE * std::abs(bestEV);

  std::vector<ActionCandidate> eligible;
  for (const auto& candidate : candidates) {
    if (candidate.expectedValue >= threshold) {
      eligible.push_back(candidate);
    }
  }

  const double temperature = std::max(1.0, 0.05 * std::abs(bestEV));

  std::vector<double> probabilities;
  probabilities.reserve(eligible.size());

  for (const auto& candidate : eligible) {
    probabilities.push_back(
      std::exp((candidate.expectedValue - bestEV) / temperature)
    );
  }

  std::discrete_distribution<size_t> distribution(probabilities.begin(),probabilities.end());

  return eligible[distribution(rng)].decision;
}

std::vector<double> AIPolicy::getWeights(const DecisionContext& context) const {
  constexpr double EPSILON = 1e-6;
  constexpr double ACTION_SCALE = 0.25;

  auto clampProbability = [&](double p) {
    return std::clamp(p, EPSILON, 1.0 - EPSILON);
  };

  auto logit = [&](double p) {
    p = clampProbability(p);
    return std::log(p / (1.0 - p));
  };

  auto sigmoid = [](double x) {
    return 1.0 / (1.0 + std::exp(-x));
  };

  std::vector<double> weights;
  if (context.totalPlayers == 0) {
    return weights;
  }
  weights.reserve(context.totalPlayers - 1);

  for (size_t i = 0; i < context.totalPlayers; i++) {
    if (i == context.playerIndex) {
      continue;
    }

    auto it = opponents.find(i);

    if (it == opponents.end()) {
      weights.push_back(0.5);
      continue;
    }

    const auto& model = it->second;

    const double foldRate = model.foldAlpha / (model.foldAlpha + model.foldBeta);
    const double bluffRate = model.bluffAlpha / (model.bluffAlpha + model.bluffBeta);
    const double fearRate = model.fearAlpha / (model.fearAlpha + model.fearBeta);

    double score = logit(model.handWeight);

    for (const auto& action : context.actionHistory) {
      if (action.playerIndex != i || action.street == Street::PreFlop) continue;

      const double commitment = std::clamp(
        static_cast<double>(action.amount) / action.moneyBefore,
        0.0, 1.0
      );
      const double effectiveBluffRate = bluffRate * (1.0 - 0.75 * commitment);

      switch (action.action) {
        case Action::Fold:
          if (action.toCall > 0) {
            score -= ACTION_SCALE * (1.0 - foldRate);
            score += ACTION_SCALE * (fearRate - 0.5);
          }
          break;

        case Action::Call:
          if (action.toCall > 0) {
            score += ACTION_SCALE * foldRate;
            score += ACTION_SCALE * (fearRate - 0.5);
          }
          break;

        case Action::Raise:
        case Action::Allin:
          score += ACTION_SCALE * (1.0 - 2 * effectiveBluffRate);
          score += ACTION_SCALE * (0.5 - fearRate);
          break;

        default:
          break;
      }
    }

    weights.push_back(sigmoid(score));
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

std::vector<ActionCandidate> AIPolicy::evaluate(const DecisionContext& context) {
  std::vector<ActionCandidate> candidates;

  if (!context.canPlay) {
    candidates.push_back({{Action::None, 0}, 0.0});
    return candidates;
  }

  if (context.toCall == 0) {
    candidates.push_back({
      {Action::Check, 0},
      std::max(0.0, evaluateCall(context))
    });
  } else {
    candidates.push_back({
      {Action::Fold, 0},
      0.0
    });

    const double callEV = evaluateCall(context);

    if (context.money <= context.toCall) {
      candidates.push_back({
        {Action::Allin, 0},
        callEV
      });
      return candidates;
    }

    candidates.push_back({
      {Action::Call, context.toCall},
      callEV
    });
  }

  if (context.money <= context.toCall) {
    return candidates;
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

    candidates.push_back({
      {Action::Raise, totalAmount},
      raiseEV
    });
  }

  const int allinIncrement = context.money - context.toCall;

  const double allinEV = evaluateRaise(context,allinIncrement);

  candidates.push_back({
    {Action::Allin, 0},
    allinEV
  });

  return candidates;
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