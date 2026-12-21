#include "ai/aiPolicy.h"
#include "cassert"
#include "iostream"
#include "vector"

Card makeCard(uint8_t rank, Suit suit) {
  return {rank, suit};
}

DecisionContext makeContext(int money,int pot,int toCall,size_t totalPlayers,std::vector<Card> holeCards,
std::vector<Card> communityCards = {}
) {
  DecisionContext context;

  context.playerIndex = 0;
  context.money = money;
  context.pot = pot;
  context.toCall = toCall;
  context.totalPlayers = totalPlayers;
  context.holeCards = std::move(holeCards);
  context.communityCards = std::move(communityCards);

  return context;
}

void testCannotPlay() {
  AIPolicy ai;

  auto context = makeContext(
    100, 50, 10, 2,
    {makeCard(14, Suit::Spades), makeCard(14, Suit::Hearts)}
  );

  context.canPlay = false;

  const auto decision = ai.decide(context);

  assert(decision.action == Action::None);
}
void testStrongHandDoesNotFold() {
  AIPolicy ai;

  auto context = makeContext(
    1000, 100, 10, 2,
    {makeCard(14, Suit::Spades), makeCard(14, Suit::Hearts)}
  );

  const auto decision = ai.decide(context);

  assert(decision.action != Action::Fold);
  assert(decision.action != Action::None);
}
void testWeakHandFolds() {
  AIPolicy ai;

  auto context = makeContext(
    1000, 20, 500, 2,
    {makeCard(2, Suit::Spades), makeCard(7, Suit::Hearts)}
  );

  const auto decision = ai.decide(context);

  assert(decision.action == Action::Fold);
}
void testShortStackDecision() {
  AIPolicy ai;

  auto context = makeContext(
    20, 100, 50, 2,
    {makeCard(14, Suit::Spades), makeCard(14, Suit::Hearts)}
  );

  const auto decision = ai.decide(context);

  if (decision.action == Action::Allin) {
    assert(decision.amount == 0);
  }

  assert(decision.action != Action::Call);
  assert(decision.action != Action::Raise);
}
void testRaiseWithinStack() {
  AIPolicy ai;

  auto context = makeContext(
    200, 100, 10, 2,
    {makeCard(14, Suit::Spades), makeCard(14, Suit::Hearts)}
  );

  const auto decision = ai.decide(context);

  if (decision.action == Action::Raise) {
    assert(decision.amount <= context.money);
    assert(decision.amount > context.toCall);
  }
}
void testValidAction() {
  AIPolicy ai;

  auto context = makeContext(
    500, 100, 20, 2,
    {makeCard(13, Suit::Spades), makeCard(13, Suit::Hearts)}
  );

  const auto decision = ai.decide(context);

  assert(decision.action != Action::None);
}


void testAIPolicyFold();
void testAIPolicyBluffFear();

void testAIpolicyMain(){
  std::cout << "Running All AI Policy Tests\n";

  testCannotPlay();
  testStrongHandDoesNotFold();
  testWeakHandFolds();
  testShortStackDecision();
  testRaiseWithinStack();
  testValidAction();
  testAIPolicyFold();
  testAIPolicyBluffFear();
}