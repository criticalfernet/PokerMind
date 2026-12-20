#include "core/Card.h"
#include "core/Deck.h"
#include "core/Hand.h"
#include <iostream>
#include <string>
#include <sstream>
#include <cassert>

void testCards(){
  Card c1 = {static_cast<uint8_t>(10),static_cast<Suit>(0)};
  Card c2 = {static_cast<uint8_t>(11),static_cast<Suit>(1)};
  Card c3 = {static_cast<uint8_t>(12),static_cast<Suit>(2)};
  Card c4 = {static_cast<uint8_t>(13),static_cast<Suit>(3)};
  Card c5 = {static_cast<uint8_t>(13),static_cast<Suit>(3)};

  std::ostringstream oss;

  oss << c1;
  assert(oss.str() == "10♣");
  oss.str("");

  oss << c2;
  assert(oss.str() == "J♦");
  oss.str("");

  oss << c3;
  assert(oss.str() == "Q♥");
  oss.str("");

  oss << c4;
  assert(oss.str() == "K♠");
  oss.str("");

  assert(c1 != c2);
  assert(c4 == c5);
}

void testDeckFull(){
  Deck d = Deck();
  for (int i = 0; i < 52; i++){
    d.draw();
  }

  bool exceptionThrown = false;
  try {
      d.draw();
  } catch (const std::runtime_error& e) {
      exceptionThrown = true;
      assert(std::string(e.what()) == "Exhausted");
  }

  assert(exceptionThrown);
}

void testDeckExcludedCards(){
  std::vector<Card> excluded = {
    {14, Suit::Spades},
    {13, Suit::Hearts},
    {2, Suit::Clubs}
  };

  Deck deck(excluded);

  for (int i = 0; i < 49; i++) {
    deck.draw();
  }

  bool threw = false;
  try {
    deck.draw();
  }
  catch (const std::runtime_error&) {
    threw = true;
  }
  assert(threw);
}

void testHandDefaultConstructor() {
  Hand hand;

  assert(hand.getHoleCardsCount() == 0);
  assert(hand.getCommCardsCount() == 0);
  assert(!hand.getFolded());
  assert(!hand.completeHoleCards());
}

void testHandConstructor() {
  std::vector<Card> holeCards = {
    {14, Suit::Spades},
    {13, Suit::Hearts}
  };

  std::vector<Card> commCards = {
    {2, Suit::Clubs},
    {3, Suit::Diamonds},
    {4, Suit::Hearts}
  };

  Hand hand(holeCards, commCards);

  assert(hand.getHoleCardsCount() == 2);
  assert(hand.getCommCardsCount() == 3);
  assert(hand.completeHoleCards());

  assert(hand.getHoleCards() == holeCards);
  assert(hand.getCommCards() == commCards);
}

void testHandAddCards() {
  Hand hand;

  std::vector<Card> cards = {
      {2, Suit::Clubs},
      {3, Suit::Diamonds},
      {4, Suit::Hearts},
      {5, Suit::Spades},
      {6, Suit::Clubs}
  };

  hand.addHoleCard(cards[0]);
  assert(hand.getHoleCardsCount() == 1);
  assert(!hand.completeHoleCards());

  hand.addHoleCard(cards[1]);
  assert(hand.getHoleCardsCount() == 2);
  assert(hand.completeHoleCards());

  hand.addHoleCard(cards[2]);
  assert(hand.getHoleCardsCount() == 2);

  for (const auto& card : cards) {
    hand.addCommCard(card);
  }

  assert(hand.getCommCardsCount() == 5);
}

void testHandFold() {
  Hand hand;
  assert(!hand.getFolded());

  hand.fold();
  assert(hand.getFolded());

  hand.fold();
  assert(hand.getFolded());
}


void coreTestsMain(){
  std::cout << "Running All Core Tests\n";
  testCards();
  testDeckFull();
  testDeckExcludedCards();
  testHandDefaultConstructor();
  testHandConstructor();
  testHandAddCards();
  testHandFold();
}