#pragma once

#include <cstdint>
#include <ostream>

enum class Suit {
  Clubs,
  Diamonds,
  Hearts,
  Spades
};

struct Card {
  uint8_t rank;
  Suit suit;
};

bool operator==(const Card& c1, const Card& c2);

std::ostream& operator<<(std::ostream& os, const Card& card);