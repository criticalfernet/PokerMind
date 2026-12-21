#pragma once

#include "core/Hand.h"
#include "core/Street.h"

#include <cstdint>
#include <vector>
#include <algorithm>
#include <unordered_map>

enum class Action : std::uint8_t {
  Allin,
  Raise,
  Call,
  Check,
  Fold,
  None
};

struct RevealedHand {
    size_t playerIndex;
    Hand hand;
};

struct HandAction {
    size_t playerIndex;
    Action action;
    int amount;
    Street street;

    int potBefore = 0;
    int toCall = 0;
    int moneyBefore = 0;
};

struct DecisionContext {
  size_t playerIndex = 0;
  int money = 0;
  int totalBet = 0;

  Street street = Street::PreFlop;
  int pot = 0;
  int currentBet = 0;
  int toCall = 0;
  size_t totalPlayers = 0;

  std::vector<Card> holeCards;
  std::vector<Card> communityCards;

  bool canPlay = true;
  std::vector<HandAction> actionHistory;
};

struct Decision {
  Action action = Action::None;
  int amount = 0;
};

class DecisionPolicy {
public:
  std::unordered_map<size_t, double> weightsMap;
  double foldBase = 0.6;

  void setFoldBase(double f) {
    foldBase = std::clamp(f, 0.0, 1.0);
  }

  std::vector<double> getWeightVector() {
    std::vector<double> result;
    result.reserve(weightsMap.size());
    for (const auto& [key, value] : weightsMap)
      result.push_back(value);
    return result;
  }

  virtual ~DecisionPolicy() = default;
  virtual Decision decide(const DecisionContext& context) = 0;
  virtual void revealHands(size_t, const std::vector<RevealedHand>&) {}
};