#include "MonteCarlo/BestHands.h"
#include <cassert>
#include <iostream>

void testGetPossibleHands_1() {
  std::vector<Card> hole = {
    {9, Suit::Clubs},
    {7, Suit::Diamonds},
  };
  std::vector<Card> comm = {
    {5, Suit::Hearts},
    {3, Suit::Clubs},
    {2, Suit::Spades},
    {8, Suit::Clubs},
    {6, Suit::Spades}
  };
  Hand hand(hole, comm);

  auto result = getPossibleHands(hand);

  assert(!result.empty());
  assert(result.size() == 991);
}

void testGetPossibleHands_2() {
  std::vector<Card> hole = {
    {9, Suit::Clubs},
    {7, Suit::Diamonds},
  };
  std::vector<Card> comm = {
    {5, Suit::Hearts},
    {3, Suit::Clubs},
    {2, Suit::Spades},
  };
  Hand hand(hole, comm);

  auto result = getPossibleHands(hand);

  assert(!result.empty());
  assert(result.size() == 1082);
}


void testGetHandWeight() {
  std::vector<Card> hole = {
    {9, Suit::Clubs},
    {7, Suit::Diamonds},
  };
  std::vector<Card> comm = {
    {5, Suit::Hearts},
    {3, Suit::Clubs},
    {2, Suit::Spades},
    {8, Suit::Clubs},
    {6, Suit::Spades}
  };
  Hand hand(hole, comm);

  auto possibleHands = getPossibleHands(hand);
  auto sorted = sortPossibleHands(possibleHands, comm);

  double weight = getHandWeight(hole, sorted);

  assert(weight >= 0.0);
  assert(weight <= 1.0);
}

void testBestHandsMain(){
  std::cout << "Running All Best Hands Tests\n";

  testGetPossibleHands_1();
  testGetPossibleHands_2();
  testGetHandWeight();
}