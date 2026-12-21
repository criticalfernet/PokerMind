#include <iostream>
#include "MonteCarlo/expected.h"

void testPreflopEquity() {
  const std::vector<Card> board;

  const std::vector<std::pair<std::string, std::vector<Card>>> tests = {
    {"AA", {
      {14, Suit::Spades},
      {14, Suit::Hearts}
    }},
    {"AK suited", {
      {14, Suit::Spades},
      {13, Suit::Spades}
    }},
    {"72 offsuit", {
      {7, Suit::Spades},
      {2, Suit::Hearts}
    }}
  };

  for (const auto& [name, cards] : tests) {
    Hand hand(cards, board);

    const auto result = expectedReturn(
      3,
      hand,
      10,
      10,
      0
    );

    std::cout << name
      << " equity: " << result.equity
      << " EV: " << result.value
      << '\n';
  }
}


void testDebugsMain(){
  testPreflopEquity();
}