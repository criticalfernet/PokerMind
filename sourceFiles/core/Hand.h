#pragma once

#include <vector>
#include <cstdint>

#include "Card.h"

class Hand {
  std::vector<Card> holeCards;
  std::vector<Card> CommCards;
  bool folded;

public:
  explicit Hand();
  Hand(const std::vector<Card>& hole, const std::vector<Card>& comm);

  const std::vector<Card>& getHoleCards() const;
  const std::vector<Card>& getCommCards() const;

  uint8_t getHoleCardsCount() const;
  uint8_t getCommCardsCount() const;
  
  bool completeHoleCards();

  void addHoleCard(const Card& card);
  void addCommCard(const Card& card);
  
  bool getFolded() const;
  void fold();
};