#pragma once

#include "core/hand.h"
#include "core/Deck.h"

#include <vector>
#include <random>

std::vector<double> buildHandCdf(size_t n, double weight);
std::vector<Card> getKnownCards(const std::vector<Hand>& hands);

std::vector<int> monteCarloStep(Deck& deck, 
  std::vector<Card>& communityCards, 
  const std::vector<std::vector<Card>>& holeCards);

std::vector<int> monteCarloStep(Deck& deck,const std::vector<Hand>& hands);
std::vector<double> monteCarlo(const std::vector<Hand>& hands, int simulations);

std::vector<int> monteCarloPartialStep(Deck& deck,const Hand& hand,const std::vector<std::array<Card, 2>>& sortedHands,
  const std::vector<std::vector<double>>& opponentCdfs,std::mt19937& rng);

double monteCarloPartial(int totalPlayers, const Hand& hand, int simulations, const std::vector<double>& weights = {});