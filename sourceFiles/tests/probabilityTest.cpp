#include "MonteCarlo/probability.h"

#include <cassert>
#include <algorithm>
#include <iostream>

void testGetKnownCards(){
  std::vector<Card> expected = {
    Card(14, Suit::Spades),
    Card(13, Suit::Hearts),
    Card(12, Suit::Clubs),
    Card(11, Suit::Diamonds),
    Card(9, Suit::Spades),
    Card(8, Suit::Spades),
    Card(2, Suit::Clubs),
    Card(3, Suit::Diamonds),
    Card(4, Suit::Hearts),
    Card(5, Suit::Clubs),
    Card(6, Suit::Diamonds)
  };

  std::vector<Card> comm(expected.begin(), expected.begin() + 3);

  std::vector<Hand> hands = {
    Hand({expected[3], expected[4]}, comm),
    Hand({expected[5], expected[6]}, comm),
    Hand({expected[7], expected[8]}, comm),
    Hand({expected[9], expected[10]}, comm)
  };

  auto result = getKnownCards(hands);

  assert(result.size() == 11);

  for (const Card& card : expected) {
    assert(std::find(result.begin(), result.end(), card) != result.end());
  }
}

void testMonteCarlo(){
  std::vector<Card> expected = {
    Card(14, Suit::Spades),
    Card(13, Suit::Hearts),
    Card(12, Suit::Clubs),
    Card(11, Suit::Diamonds),
    Card(9, Suit::Spades),
    Card(8, Suit::Spades),
    Card(2, Suit::Clubs),
    Card(3, Suit::Diamonds),
    Card(4, Suit::Hearts),
    Card(5, Suit::Clubs),
    Card(6, Suit::Diamonds),
    Card(7, Suit::Hearts),
    Card(10, Suit::Clubs),
    Card(14, Suit::Diamonds),
    Card(3, Suit::Spades),
    Card(5, Suit::Hearts),
    Card(7, Suit::Clubs)
  };

  std::vector<Card> comm(expected.begin(), expected.begin() + 3);

  std::vector<Hand> hands = {
    Hand({expected[3], expected[4]}, comm),
    Hand({expected[5], expected[6]}, comm),
    Hand({expected[7], expected[8]}, comm),
    Hand({expected[9], expected[10]}, comm),
    Hand({expected[11], expected[12]}, comm),
    Hand({expected[13], expected[14]}, comm),
    Hand({expected[15], expected[16]}, comm)
  };

  auto results = monteCarlo(hands,10000);
  assert(results.size() == hands.size());

  double sum = 0.0;
  for (double p : results) {
    assert(p >= 0.0 && p <= 1.0);
    sum += p;
  }
  assert(std::abs(sum - 1.0) < 1e-9);
}

void testMonteCarloTie() {
  std::vector<Card> comm = {
    Card(10, Suit::Spades),
    Card(11, Suit::Spades),
    Card(12, Suit::Spades),
    Card(13, Suit::Spades),
    Card(14, Suit::Spades)
  };

  std::vector<Hand> hands = {
    Hand({Card(2, Suit::Hearts), Card(3, Suit::Hearts)}, comm),
    Hand({Card(4, Suit::Clubs), Card(5, Suit::Clubs)}, comm),
    Hand({Card(6, Suit::Diamonds), Card(7, Suit::Diamonds)}, comm)
  };

  auto results = monteCarlo(hands, 10000);

  assert(results.size() == 3);

  for (double p : results) {
    assert(std::abs(p - 1.0 / 3.0) < 1e-9);
  }

  double sum = 0.0;
  for (double p : results) {
    sum += p;
  }

  assert(std::abs(sum - 1.0) < 1e-9);
}

void testMonteCarloGuaranteedWin() {
  std::vector<Card> comm = {
    Card(10, Suit::Spades),
    Card(11, Suit::Spades),
    Card(12, Suit::Spades),
    Card(2, Suit::Hearts),
    Card(3, Suit::Clubs)
  };

  std::vector<Hand> hands = {
    Hand({Card(13, Suit::Spades), Card(1, Suit::Spades)}, comm),
    Hand({Card(4, Suit::Hearts), Card(5, Suit::Hearts)}, comm),
    Hand({Card(6, Suit::Clubs), Card(7, Suit::Diamonds)}, comm)
  };

  auto results = monteCarlo(hands, 100);

  assert(results.size() == 3);

  assert(std::abs(results[0] - 1.0) < 1e-9);
  assert(std::abs(results[1]) < 1e-9);
  assert(std::abs(results[2]) < 1e-9);

  double sum = 0.0;
  for (double p : results) {
    sum += p;
  }

  assert(std::abs(sum - 1.0) < 1e-9);
}

void testMonteCarloPartialTie() {
  std::vector<Card> comm = {
    Card(10, Suit::Spades),
    Card(11, Suit::Spades),
    Card(12, Suit::Spades),
    Card(13, Suit::Spades),
    Card(14, Suit::Spades)
  };

  Hand hand(
    {Card(2, Suit::Hearts), Card(3, Suit::Hearts)},
    comm
  );

  int totalPlayers = 3;
  int simulations = 100;

  std::vector<std::vector<double>> weightTests = {
    {0.5, 0.5},
    {0.1, 0.9},
    {0.9, 0.1},
    {0.0, 1.0},
    {1.0, 0.0}
  };

  for (const auto& weights : weightTests) {
    double result = monteCarloPartial(
      totalPlayers,
      hand,
      simulations,
      weights
    );

    assert(std::abs(result - 1.0 / 3.0) < 1e-9);
  }
}


void testMonteCarloPartialWeights() {
  std::vector<Card> comm = {
    Card(2, Suit::Hearts),
    Card(7, Suit::Clubs),
    Card(9, Suit::Diamonds)
  };

  Hand hand(
    {Card(3, Suit::Spades), Card(4, Suit::Spades)},
    comm
  );

  const int totalPlayers = 2;
  const int simulations = 10000;

  std::vector<double> weights = {
    0.001, 0.25, 0.50 ,0.75, 0.99
  };

  std::vector<double> results;

  for (double weight : weights) {
    double equity = monteCarloPartial(
      totalPlayers,
      hand,
      simulations,
      {weight}
    );

    results.push_back(equity);
  }

  assert(results[0] > results[2]);
  assert(results[2] > results[4]);
}


void testProbabilityMain(){
  std::cout << "Running All Probability Tests\n";

  testGetKnownCards();
  testMonteCarlo();
  testMonteCarloTie();
  testMonteCarloGuaranteedWin();
  testMonteCarloPartialTie();
  testMonteCarloPartialWeights();
}