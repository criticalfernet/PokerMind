#include "core/evaluator.h"
#include <cassert>
#include <vector>
#include <iostream>

void testRoyalFlush() {
  Hand hand = Hand(
    {{14, Suit::Hearts}, {13, Suit::Hearts}},
    {
      {12, Suit::Hearts},
      {11, Suit::Hearts},
      {10, Suit::Hearts},
      {2, Suit::Clubs},
      {3, Suit::Spades}
    }
  );

  assert(evaluateHand(hand).category == HandCategory::RoyalFlush);
}

void testStraightFlush() {
  Hand hand = Hand(
    {{9, Suit::Hearts}, {8, Suit::Hearts}},
      {
        {7, Suit::Hearts},
        {6, Suit::Hearts},
        {5, Suit::Hearts},
        {2, Suit::Clubs},
        {3, Suit::Spades}
      }
  );

  assert(evaluateHand(hand).category == HandCategory::StraightFlush);
}

void testFourOfAKind() {
  Hand hand = Hand(
    {{9, Suit::Hearts}, {9, Suit::Spades}},
    {
      {9, Suit::Clubs},
      {9, Suit::Diamonds},
      {14, Suit::Hearts},
      {2, Suit::Clubs},
      {3, Suit::Spades}
    }
  );

  assert(evaluateHand(hand).category == HandCategory::FourOfAKind);
}

void testFullHouse() {
  Hand hand = Hand(
    {{8, Suit::Hearts}, {8, Suit::Spades}},
    {
      {8, Suit::Clubs},
      {13, Suit::Diamonds},
      {13, Suit::Hearts},
      {2, Suit::Clubs},
      {3, Suit::Spades}
    }
  );

  assert(evaluateHand(hand).category == HandCategory::FullHouse);
}

void testFlush() {
  Hand hand = Hand(
    {{14, Suit::Hearts}, {10, Suit::Hearts}},
    {
      {7, Suit::Hearts},
      {5, Suit::Hearts},
      {3, Suit::Hearts},
      {2, Suit::Clubs},
      {4, Suit::Spades}
  }
  );

  assert(evaluateHand(hand).category == HandCategory::Flush);
}

void testStraight() {
  Hand hand = Hand(
    {{14, Suit::Hearts}, {2, Suit::Spades}},
    {
      {3, Suit::Clubs},
      {4, Suit::Diamonds},
      {5, Suit::Hearts},
      {9, Suit::Clubs},
      {11, Suit::Spades}
    }
  );

  HandRank result = evaluateHand(hand);

  assert(result.category == HandCategory::Straight);
}

void testThreeOfAKind() {
  Hand hand = Hand(
    {{7, Suit::Hearts}, {7, Suit::Spades}},
    {
      {7, Suit::Clubs},
      {14, Suit::Diamonds},
      {13, Suit::Hearts},
      {2, Suit::Clubs},
      {3, Suit::Spades}
    }
  );

  assert(evaluateHand(hand).category == HandCategory::ThreeOfAKind);
}

void testTwoPair() {
  Hand hand = Hand(
    {{10, Suit::Hearts}, {10, Suit::Spades}},
    {
      {8, Suit::Clubs},
      {8, Suit::Diamonds},
      {14, Suit::Hearts},
      {2, Suit::Clubs},
      {3, Suit::Spades}
    }
  );

  assert(evaluateHand(hand).category == HandCategory::TwoPair);
}

void testOnePair() {
  Hand hand = Hand(
    {{12, Suit::Hearts}, {12, Suit::Spades}},
    {
      {14, Suit::Clubs},
      {10, Suit::Diamonds},
      {8, Suit::Hearts},
      {4, Suit::Clubs},
      {2, Suit::Spades}
    }
  );

  assert(evaluateHand(hand).category == HandCategory::OnePair);
}

void testHighCard() {
  Hand hand = Hand(
    {{14, Suit::Hearts}, {11, Suit::Spades}},
    {
      {9, Suit::Clubs},
      {7, Suit::Diamonds},
      {5, Suit::Hearts},
      {3, Suit::Clubs},
      {2, Suit::Spades}
    }
  );

  assert(evaluateHand(hand).category == HandCategory::HighCard);
}

void testHandComparison() {
  HandRank pair = {
    HandCategory::OnePair,
    {10, 14, 13, 9, 0}
  };

  HandRank twoPair = {
    HandCategory::TwoPair,
    {8, 7, 14, 0, 0}
  };

  assert(pair < twoPair);
  assert(twoPair > pair);
  assert(pair == pair);
}

void testKickerComparison() {
  HandRank first = {
    HandCategory::OnePair,
    {10, 14, 13, 9, 0}
  };

  HandRank second = {
    HandCategory::OnePair,
    {10, 14, 12, 9, 0}
  };

  assert(first > second);
}

void evaluatorTestsMain() {
  std::cout << "Running All Evaluator Tests\n";

  testRoyalFlush();
  testStraightFlush();
  testFourOfAKind();
  testFullHouse();
  testFlush();
  testStraight();
  testThreeOfAKind();
  testTwoPair();
  testOnePair();
  testHighCard();
  testHandComparison();
  testKickerComparison();
}