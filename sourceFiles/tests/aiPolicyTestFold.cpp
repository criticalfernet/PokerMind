#include <cassert>
#include "iostream"
#include "ai/aiPolicy.h"


class TestAIPolicy : public AIPolicy {
public:
  using AIPolicy::opponents;
  using AIPolicy::actionHistory;
  using AIPolicy::updateOpponentModel;
};

void testFoldModelUpdatesOnFold() {
  TestAIPolicy policy;

  policy.actionHistory = {
    {1, Action::Fold, 0, Street::Flop, 100, 20}
  };

  Hand hand(
    {{14, Suit::Spades}, {13, Suit::Spades}},
    {{2, Suit::Hearts}, {7, Suit::Diamonds}, {9, Suit::Clubs}}
  );

  policy.updateOpponentModel(1, RevealedHand{1, hand});

  const auto& model = policy.opponents.at(1);

  assert(model.foldAlpha == 3.0);
  assert(model.foldBeta == 2.0);
}
void testFoldModelUpdatesOnCall() {
  TestAIPolicy policy;

  policy.actionHistory = {
    {1, Action::Call, 20, Street::Flop, 100, 20}
  };

  Hand hand(
    {{14, Suit::Spades}, {13, Suit::Spades}},
    {{2, Suit::Hearts}, {7, Suit::Diamonds}, {9, Suit::Clubs}}
  );

  policy.updateOpponentModel(1, RevealedHand{1, hand});

  const auto& model = policy.opponents.at(1);

  assert(model.foldAlpha == 2.0);
  assert(model.foldBeta == 3.0);
}
void testFoldModelIgnoresActionsWithoutBet() {
  TestAIPolicy policy;

  policy.actionHistory = {
    {1, Action::Raise, 40, Street::Flop, 100, 0},
    {1, Action::Check, 0, Street::Turn, 100, 0}
  };

  Hand hand(
    {{14, Suit::Spades}, {13, Suit::Spades}},
    {{2, Suit::Hearts}, {7, Suit::Diamonds}, {9, Suit::Clubs}}
  );

  policy.updateOpponentModel(1, RevealedHand{1, hand});

  const auto& model = policy.opponents.at(1);

  assert(model.foldAlpha == 2.0);
  assert(model.foldBeta == 2.0);
}
void testFoldModelIgnoresPreflopActions() {
  TestAIPolicy policy;

  policy.actionHistory = {
    {1, Action::Fold, 0, Street::PreFlop, 100, 20}
  };

  Hand hand(
    {{14, Suit::Spades}, {13, Suit::Spades}},
    {{2, Suit::Hearts}, {7, Suit::Diamonds}, {9, Suit::Clubs}}
  );

  policy.updateOpponentModel(1, RevealedHand{1, hand});

  const auto& model = policy.opponents.at(1);

  assert(model.foldAlpha == 2.0);
  assert(model.foldBeta == 2.0);
}

void testAIPolicyFold() {
  std::cout << "Running AI Policy Fold Tests\n";

  testFoldModelUpdatesOnFold();
  testFoldModelUpdatesOnCall();
  testFoldModelIgnoresActionsWithoutBet();
  testFoldModelIgnoresPreflopActions();
}