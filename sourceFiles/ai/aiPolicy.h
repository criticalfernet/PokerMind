#pragma once

#include <vector>
#include <unordered_map>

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

class AIPolicy : public DecisionPolicy{
private:
  size_t playerIndex = 0;

  double getStrength(const RevealedHand& revealed,Street street) const;
  std::vector<double> getWeights(const DecisionContext& context) const;

  Decision evaluate(const DecisionContext& context);
  double evaluateCall(const DecisionContext& context);
  double evaluateRaise(const DecisionContext& context,int raiseAmount);

  Decision selectAction(const DecisionContext& context);

protected:
  std::unordered_map<size_t, OpponentModel> opponents;
  std::vector<HandAction> actionHistory;
  void updateOpponentModel(size_t opponentIndex,const RevealedHand& hand);

public:
  AIPolicy() = default;
  Decision decide(const DecisionContext& context) override;
  void revealHands(size_t playerIndex, const std::vector<RevealedHand>& hands) override;
};