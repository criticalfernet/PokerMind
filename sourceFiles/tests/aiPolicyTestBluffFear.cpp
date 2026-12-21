#include <cassert>
#include "iostream"
#include "ai/aiPolicy.h"


class TestAIPolicy : public AIPolicy {
public:
  using AIPolicy::opponents;
  using AIPolicy::actionHistory;
  using AIPolicy::getWeights;
  using AIPolicy::updateOpponentModel;
};

Hand makeWeakHand() {
  return Hand(
    {{2, Suit::Clubs}, {7, Suit::Diamonds}},
    {
      {3, Suit::Spades},
      {6, Suit::Hearts},
      {9, Suit::Clubs},
      {11, Suit::Diamonds},
      {14, Suit::Spades}
    }
  );
}

Hand makeStrongHand() {
  return Hand(
    {{13, Suit::Hearts}, {13, Suit::Diamonds}},
    {
      {13, Suit::Spades},
      {13, Suit::Clubs},
      {3, Suit::Spades},
      {6, Suit::Hearts},
      {9, Suit::Clubs}
    }
  );
}


void testWeakRaiseIncreasesBluffAlpha() {
  TestAIPolicy policy;

  policy.actionHistory = {
    {1, Action::Raise, 40, Street::River, 100, 20}
  };

  policy.updateOpponentModel(1, {1, makeWeakHand()});

  const auto& model = policy.opponents.at(1);

  assert(model.bluffAlpha == 3.0);
  assert(model.bluffBeta == 2.0);
}
void testStrongRaiseIncreasesBluffBeta() {
  TestAIPolicy policy;

  policy.actionHistory = {
    {1, Action::Raise, 40, Street::River, 100, 20}
  };

  policy.updateOpponentModel(1, {1, makeStrongHand()});

  const auto& model = policy.opponents.at(1);

  assert(model.bluffAlpha == 2.0);
  assert(model.bluffBeta == 3.0);
}
void testPreflopRaiseDoesNotUpdateBluff() {
  TestAIPolicy policy;

  policy.actionHistory = {
    {1, Action::Raise, 40, Street::PreFlop, 100, 20}
  };

  policy.updateOpponentModel(1, {1, makeWeakHand()});

  const auto& model = policy.opponents.at(1);

  assert(model.bluffAlpha == 2.0);
  assert(model.bluffBeta == 2.0);
}


void testStrongCallIncreasesFearAlpha() {
  TestAIPolicy policy;

  policy.actionHistory = {
    {1, Action::Call, 20, Street::River, 100, 20}
  };

  policy.updateOpponentModel(1, {1, makeStrongHand()});

  const auto& model = policy.opponents.at(1);

  assert(model.fearAlpha == 3.0);
  assert(model.fearBeta == 2.0);
}
void testStrongRaiseIncreasesFearBeta() {
  TestAIPolicy policy;

  policy.actionHistory = {
    {1, Action::Raise, 40, Street::River, 100, 20}
  };

  policy.updateOpponentModel(1, {1, makeStrongHand()});

  const auto& model = policy.opponents.at(1);

  assert(model.fearAlpha == 2.0);
  assert(model.fearBeta == 3.0);
}

void testRevealHandsLearnsHistoryOnlyOnce() {
  TestAIPolicy policy;

  DecisionContext context;
  context.playerIndex = 0;
  context.canPlay = false;

  context.actionHistory = {
    {1, Action::Fold, 0, Street::PreFlop, 100, 20},
    {1, Action::Fold, 0, Street::Flop, 100, 20}
  };

  policy.decide(context);

  std::vector<RevealedHand> hands = {
    {0, makeWeakHand()},
    {1, makeWeakHand()}
  };

  policy.revealHands(0, hands);

  const auto& model = policy.opponents.at(1);

  assert(model.foldAlpha == 3.0);
  assert(model.foldBeta == 2.0);

  assert(policy.actionHistory.empty());

  policy.revealHands(0, hands);

  assert(model.foldAlpha == 3.0);
  assert(model.foldBeta == 2.0);
}


void testHighBluffRateRaiseProducesWeakRange() {
  TestAIPolicy policy;

  policy.playerIndex = 0;

  auto& model = policy.opponents[1];

  model.handWeight = 0.5;

  model.bluffAlpha = 100.0;
  model.bluffBeta = 1.0;

  model.fearAlpha = 2.0;
  model.fearBeta = 2.0;

  DecisionContext context;
  context.playerIndex = 0;
  context.totalPlayers = 2;

  context.actionHistory = {
    {1, Action::Raise, 100, Street::River, 200, 50, 200}
  };

  const auto weights = policy.getWeights(context);

  assert(weights.size() == 1);
  assert(weights[0] < 0.5);
}
void testLowBluffRateRaiseProducesStrongRange() {
  TestAIPolicy policy;

  policy.playerIndex = 0;

  auto& model = policy.opponents[1];

  model.handWeight = 0.5;

  // Very low bluff tendency.
  model.bluffAlpha = 1.0;
  model.bluffBeta = 100.0;

  model.fearAlpha = 2.0;
  model.fearBeta = 2.0;

  DecisionContext context;
  context.playerIndex = 0;
  context.totalPlayers = 2;

  context.actionHistory = {
    {1, Action::Raise, 100, Street::River, 200, 50, 200}
  };

  const auto weights = policy.getWeights(context);

  assert(weights.size() == 1);
  assert(weights[0] > 0.5);
}

void testAIPolicyBluffFear() {
  std::cout << "Running AI Policy Bluff & Fear Tests\n";

  testWeakRaiseIncreasesBluffAlpha();
  testStrongRaiseIncreasesBluffBeta();
  testPreflopRaiseDoesNotUpdateBluff();
  testStrongCallIncreasesFearAlpha();
  testStrongRaiseIncreasesFearBeta();
  testRevealHandsLearnsHistoryOnlyOnce();
  testHighBluffRateRaiseProducesWeakRange();
  testLowBluffRateRaiseProducesStrongRange();
}