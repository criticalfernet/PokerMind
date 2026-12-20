#pragma once

#include "core/Deck.h"
#include "ai/Player.h"
#include "core/evaluator.h"

class Simulator {
  std::vector<Player> players;
  std::vector<Hand> hands{};
  size_t dealerPosition = 0;
  int currentBet = 0;
  int pot = 0;

  Deck deck;
  std::vector<Card> communityCards;
  std::vector<HandAction> actionHistory;

  Street street = Street::PreFlop;
  static constexpr int SMALL_BLIND = 10;

  std::vector<size_t> bestAmong(const std::vector<size_t>& eligible,const std::vector<HandRank>& ranks) const;
  void payOut(int amount, const std::vector<size_t>& winners);

public:
  Simulator() {}
  void addPlayer(std::int64_t startingMoney, std::unique_ptr<DecisionPolicy> policy = nullptr);

  Street getStreet() const;
  const std::vector<Hand>& getHands() const;
  int getPot() const;
  const std::vector<Player>& getPlayers() const;
  size_t activePlayerCount() const;
  size_t actingPlayerCount() const;

  void revealHands();

  void startHand();
  bool dealNextStreet();
  void beginBettingRound();
  std::pair<HandRank, std::vector<int>> getWinners();
  void distributePot();
  void playHand();
};