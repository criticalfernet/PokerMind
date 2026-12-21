#pragma once

#include <vector>
#include <unordered_map>
#include <random>

#include "decisionPolicy.h"

struct OpponentModel {
  double handWeight = 0.5;

  double foldAlpha = 2.0;
  double foldBeta = 2.0;

  double bluffAlpha = 2.0;
  double bluffBeta = 2.0;

  double fearAlpha = 2.0;
  double fearBeta = 2.0;
};

struct ActionCandidate {
  Decision decision;
  double expectedValue;
};

class AIPolicy : public DecisionPolicy{
private:
  double getStrength(const RevealedHand& revealed,Street street) const;
  
  std::vector<ActionCandidate> evaluate(const DecisionContext& context);
  double evaluateCall(const DecisionContext& context);
  double evaluateRaise(const DecisionContext& context,int raiseAmount);
  
  Decision selectAction(const DecisionContext& context);
  
protected:
  std::mt19937 rng{std::random_device{}()};
  std::unordered_map<size_t, OpponentModel> opponents;
  std::vector<HandAction> actionHistory;
  std::vector<double> getWeights(const DecisionContext& context) const;
  void updateOpponentModel(size_t opponentIndex,const RevealedHand& hand);

public:
  size_t playerIndex = 0; 
  AIPolicy() = default;
  Decision decide(const DecisionContext& context) override;
  void revealHands(size_t playerIndex, const std::vector<RevealedHand>& hands) override;
};