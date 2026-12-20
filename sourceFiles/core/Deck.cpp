#include "Deck.h"

#include <random>
#include <algorithm>

Deck::Deck() {
  size_t i = 0;
  for (int suit = 0; suit < 4; suit++){
    for (int rank = 2; rank <= 14; rank++){
      cards[i++] = {
        static_cast<uint8_t>(rank),
        static_cast<Suit>(suit)
      };
    }
  }
}

Deck::Deck(const std::vector<Card>& excluded) {
  bool blocked[4][15] = {};
  for(const Card& c: excluded) {
    int suit = static_cast<int>(c.suit);
    blocked[suit][c.rank] = true;
  }
  size = 0;
  for (int suit = 0; suit < 4; suit++){
    for (int rank = 2; rank <= 14; rank++){
      if(blocked[suit][rank]) continue;
      cards[size++] = {
        static_cast<uint8_t>(rank),
        static_cast<Suit>(suit)
      };
    }
  }
}

Card Deck::draw() {
  if(index >= size) throw std::runtime_error("Exhausted");
  return cards[index++];
}


void Deck::shuffle() {
  static thread_local std::mt19937 rng(std::random_device{}());
  std::shuffle(cards.begin(), cards.begin() + size, rng);
  index = 0;
}


void Deck::remove(const Card& c) {
    for (size_t i = index; i < size; ++i) {
      if (cards[i].rank == c.rank && cards[i].suit == c.suit) {
        cards[i] = cards[size - 1];
        --size;
        return;
      }
    }
  }