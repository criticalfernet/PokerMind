#pragma once

#include <cstdint>
#include <array>
#include <vector>

#include "Hand.h"

enum class HandCategory : uint8_t {
  None,
  HighCard,
  OnePair,
  TwoPair,
  ThreeOfAKind,
  Straight,
  Flush,
  FullHouse,
  FourOfAKind,
  StraightFlush,
  RoyalFlush
};

using RankCounts = std::array<int, 15>;

struct HandRank {
  HandCategory category = HandCategory::None;
  std::array<uint8_t, 5> kickers{};

  auto operator<=>(const HandRank& other) const = default;
};

HandRank make_rank(HandCategory category, std::initializer_list<uint8_t> values);

uint8_t getStraightHigh(uint16_t m);
int checkFlush(const int (&suitCnt)[4]);

HandRank evaluateLessFive(const std::vector<Card>& cards);
HandRank evaluateFive(const std::array<Card, 5>& cards);
HandRank evaluateTexas(const std::array<Card, 7>& cards);

HandRank evaluateHand(const std::vector<Card>& comm,const std::vector<Card>& hole);
HandRank evaluateHand(const Hand& hand);