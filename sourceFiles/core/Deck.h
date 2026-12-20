#pragma once

#include <array>
#include <vector>

#include "Card.h"

class Deck{
  std::array<Card,52> cards;
  size_t index = 0;
  size_t size = 52;

public:
  Deck();
  Deck(const std::vector<Card>& excluded);
  Card draw();
  void shuffle();
  void remove(const Card& c);
};