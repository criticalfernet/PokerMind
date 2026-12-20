#pragma once

#include "vector"
#include <array>
// #include <cstdint>

#include "core/hand.h"
#include "core/evaluator.h"

HandRank rankHoleOnBoard(const std::array<Card, 2>& hole, const std::vector<Card>& comm);

std::vector<std::array<Card,2>> getPossibleHands(const Hand& hand);
std::vector<std::array<Card, 2>> sortPossibleHands(const std::vector<std::array<Card, 2>>& possibleHands, const std::vector<Card>& comm);

int findHandRank(const std::vector<Card>& target, const std::vector<std::array<Card,2>>& hands);
double getHandWeight(const std::vector<Card>& target, const std::vector<std::array<Card,2>>& hands);