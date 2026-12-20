#include <iostream>
#include <cassert>
#include <cmath>
#include <limits>
#include "MonteCarlo/expected.h"

constexpr double EPS = 1e-5;

bool approxEqual(double a, double b, double eps = EPS) {
  return std::abs(a - b) <= eps;
}
Hand makeTieHand() {
  std::vector<Card> community = {
    {10, Suit::Spades},
    {11, Suit::Spades},
    {12, Suit::Spades},
    {13, Suit::Spades},
    {14, Suit::Spades}
  };

  return Hand(
    {
      {2, Suit::Hearts},
      {3, Suit::Hearts}
    },
    community
  );
}

void testExpectedReturnEquityAndEV() {
  Hand hand = makeTieHand();

  const int players = 3;
  const int pot = 300;
  const int toCall = 30;
  const int totalBet = 100;

  ExpectedReturn result = expectedReturn(
    players, hand, pot, toCall, totalBet
  );

  const double equity = 1.0 / 3.0;

  const double expectedValue =
    equity * pot - (1.0 - equity) * toCall;

  assert(approxEqual(result.equity, equity));
  assert(approxEqual(result.value, expectedValue));

  assert(approxEqual(
    result.netValue,
    expectedValue - totalBet
  ));

  assert(approxEqual(
    result.breakEven,
    static_cast<double>(toCall) / (pot + toCall)
  ));

  assert(result.profit);
}
void testExpectedReturnPositiveEV() {
  Hand hand = makeTieHand();

  ExpectedReturn result = expectedReturn(
    3, hand, 300, 30, 0
  );

  assert(result.value > 0.0);
  assert(result.profit);
  assert(approxEqual(result.value, 80.0));
}
void testExpectedReturnNegativeEV() {
  Hand hand = makeTieHand();

  ExpectedReturn result = expectedReturn(
    3, hand, 100, 100, 0
  );

  assert(result.value < 0.0);
  assert(!result.profit);

  assert(approxEqual(
    result.value,
    -100.0 / 3.0
  ));
}
void testExpectedReturnBreakEven() {
  Hand hand = makeTieHand();

  ExpectedReturn result = expectedReturn(
    4, hand, 75, 25, 0
  );

  assert(approxEqual(result.equity, 0.25));
  assert(approxEqual(result.value, 0.0));
  assert(approxEqual(result.breakEven, 0.25));
  assert(!result.profit);
}
void testExpectedReturnZeroToCall() {
  Hand hand = makeTieHand();

  ExpectedReturn result = expectedReturn(
    3, hand, 300, 0, 50
  );

  const double equity = 1.0 / 3.0;

  assert(approxEqual(result.equity, equity));
  assert(approxEqual(result.value, equity * 300));
  assert(approxEqual(result.breakEven, 0.0));

  assert(approxEqual(
    result.netValue,
    result.value - 50
  ));

  assert(result.profit);
}
void testExpectedReturnNegativeToCall() {
  Hand hand = makeTieHand();

  ExpectedReturn negative = expectedReturn(
    3, hand, 300, -20, 50
  );

  ExpectedReturn zero = expectedReturn(
    3, hand, 300, 0, 50
  );

  assert(approxEqual(negative.equity, zero.equity));
  assert(approxEqual(negative.value, zero.value));
  assert(approxEqual(negative.netValue, zero.netValue));
  assert(approxEqual(negative.breakEven, zero.breakEven));

  assert(negative.profit == zero.profit);
}
void testExpectedReturnTotalBetAccounting() {
  Hand hand = makeTieHand();

  ExpectedReturn lowInvestment = expectedReturn(
    3, hand, 300, 30, 50
  );

  ExpectedReturn highInvestment = expectedReturn(
    3, hand, 300, 30, 200
  );

  assert(approxEqual(
    lowInvestment.equity,
    highInvestment.equity
  ));

  assert(approxEqual(
    lowInvestment.value,
    highInvestment.value
  ));

  assert(approxEqual(
    lowInvestment.breakEven,
    highInvestment.breakEven
  ));

  assert(approxEqual(
    lowInvestment.netValue - highInvestment.netValue,
    150.0
  ));

  assert(lowInvestment.profit);
  assert(highInvestment.profit);

  assert(highInvestment.netValue < lowInvestment.netValue);
}
void testExpectedReturnProfitIgnoresSunkCost() {
  Hand hand = makeTieHand();

  ExpectedReturn result = expectedReturn(
    3, hand, 300, 30, 10000
  );

  assert(result.netValue < 0.0);

  assert(result.value > 0.0);
  assert(result.profit);
}
void testExpectedReturnDifferentPlayerCounts() {
  Hand hand = makeTieHand();

  ExpectedReturn headsUp = expectedReturn(
    2, hand, 100, 10, 0
  );

  ExpectedReturn threePlayers = expectedReturn(
    3, hand, 100, 10, 0
  );

  assert(approxEqual(headsUp.equity, 0.5));
  assert(approxEqual(threePlayers.equity, 1.0 / 3.0));

  assert(headsUp.equity > threePlayers.equity);
}

void testExpectedRaiseNoRaise() {
  const double probability = 0.5;

  const double result = expectedRaise(
    probability, 0.8, 100, 20, 0, 2, 0.5
  );

  const double expected = 0.5 * 100 - 0.5 * 20;

  assert(approxEqual(result, expected));
}
void testExpectedRaiseNoFolds() {
  const double probability = 0.6;
  const double pStrong = 0.3;

  const int pot = 100;
  const int toCall = 20;
  const int x = 30;
  const int opponents = 2;

  const double sizeFrac =
    static_cast<double>(x) / (pot + x);

  const double pCalled =
    probability +
    (pStrong - probability) * sizeFrac * sizeFrac;

  const double investment = toCall + x;

  const double expected =
    pCalled * (pot + opponents * x)
    - (1.0 - pCalled) * investment;

  const double result = expectedRaise(
    probability, pStrong, pot, toCall, x, opponents, 0.0
  );

  assert(approxEqual(result, expected));
}
void testExpectedRaiseEveryoneFolds() {
  const double result = expectedRaise(
    0.6, 0.3, 0, 20, 30, 2, 1.0
  );

  assert(approxEqual(result, -50.0));
}
void testExpectedRaisePessimisticEquity() {
  const double normal = expectedRaise(
    0.7, 0.7, 200, 20, 50, 2, 0.5
  );

  const double pessimistic = expectedRaise(
    0.7, 0.2, 200, 20, 50, 2, 0.5
  );

  assert(normal > pessimistic);
}
void testExpectedRaiseDifferentRaiseSizes() {
  const double smallRaise = expectedRaise(
    0.6, 0.3, 200, 20, 20, 2, 0.5
  );

  const double largeRaise = expectedRaise(
    0.6, 0.3, 200, 20, 80, 2, 0.5
  );

  assert(!approxEqual(smallRaise, largeRaise));
}
void testExpectedRaiseMoreOpponents() {
  const double twoOpponents = expectedRaise(
    0.6, 0.3, 200, 20, 50, 2, 0.5
  );

  const double threeOpponents = expectedRaise(
    0.6, 0.3, 200, 20, 50, 3, 0.5
  );

  assert(std::isfinite(twoOpponents));
  assert(std::isfinite(threeOpponents));
}
void testExpectedRaiseZeroInvestment() {
  const double result = expectedRaise(
    0.6, 0.3, 100, 0, 0, 2, 0.5
  );

  assert(approxEqual(result, 0.0));
}
void testExpectedRaiseInvalidProbability() {
  bool thrown = false;

  try {
    expectedRaise(1.5, 0.3, 100, 20, 30, 2, 0.5);
  } catch (const std::invalid_argument&) {
    thrown = true;
  }

  assert(thrown);
}
void testExpectedRaiseInvalidOpponents() {
  bool thrown = false;

  try {
    expectedRaise(0.6, 0.3, 100, 20, 30, 0, 0.5);
  } catch (const std::invalid_argument&) {
    thrown = true;
  }

  assert(thrown);
}
void testExpectedRaiseNegativeRaise() {
  bool thrown = false;

  try {
    expectedRaise(0.6, 0.3, 100, 20, -10, 2, 0.5);
  } catch (const std::invalid_argument&) {
    thrown = true;
  }

  assert(thrown);
}

void testExpectedMain(){
  std::cout << "Running All Expected Tests\n";

  testExpectedReturnEquityAndEV();
  testExpectedReturnPositiveEV();
  testExpectedReturnNegativeEV();
  testExpectedReturnBreakEven();
  testExpectedReturnZeroToCall();
  testExpectedReturnNegativeToCall();
  testExpectedReturnTotalBetAccounting();
  testExpectedReturnProfitIgnoresSunkCost();
  testExpectedReturnDifferentPlayerCounts();

  testExpectedRaiseNoRaise();
  testExpectedRaiseNoFolds();
  testExpectedRaiseEveryoneFolds();
  testExpectedRaisePessimisticEquity();
  testExpectedRaiseDifferentRaiseSizes();
  testExpectedRaiseMoreOpponents();
  testExpectedRaiseZeroInvestment();
  testExpectedRaiseInvalidProbability();
  testExpectedRaiseInvalidOpponents();
  testExpectedRaiseNegativeRaise();
}