
#include "main/simulator.h"

#include <cassert>
#include <functional>
#include <iostream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <vector>

class CoutSilencer {
  std::ostringstream sink;
  std::streambuf* oldBuffer;

public:
  CoutSilencer()
    : oldBuffer(std::cout.rdbuf(sink.rdbuf())) {}

  ~CoutSilencer() {
    std::cout.rdbuf(oldBuffer);
  }

  CoutSilencer(const CoutSilencer&) = delete;
  CoutSilencer& operator=(const CoutSilencer&) = delete;
};

struct PolicyState {
  std::vector<DecisionContext> contexts;

  int revealCalls = 0;
  std::vector<size_t> revealedPlayerIndices;
};

class MockPolicy : public DecisionPolicy {
  std::function<Decision(const DecisionContext&)> strategy;
  std::shared_ptr<PolicyState> state;

public:
  MockPolicy(
    std::function<Decision(const DecisionContext&)> strategy,
    std::shared_ptr<PolicyState> state
  )
    : strategy(std::move(strategy)),
      state(std::move(state)) {}

  Decision decide(const DecisionContext& context) override {
    state->contexts.push_back(context);
    return strategy(context);
  }

  void revealHands(
    size_t,
    const std::vector<RevealedHand>& hands
  ) override {
    state->revealCalls++;

    for (const auto& hand : hands)
      state->revealedPlayerIndices.push_back(hand.playerIndex);
  }
};

std::unique_ptr<DecisionPolicy> makePolicy(const std::shared_ptr<PolicyState>& state,
  std::function<Decision(const DecisionContext&)> strategy
) {
  return std::make_unique<MockPolicy>(
    std::move(strategy),
    state
  );
}

Decision foldDecision(const DecisionContext&) {
  return {Action::Fold, 0};
}

void testInitialState() {
  Simulator sim;

  assert(sim.getStreet() == Street::PreFlop);
  assert(sim.getPot() == 0);
  assert(sim.getHands().empty());
  assert(sim.getPlayers().empty());

  assert(sim.activePlayerCount() == 0);
  assert(sim.actingPlayerCount() == 0);
}

void testAddPlayers() {
  Simulator sim;

  sim.addPlayer(1000);
  sim.addPlayer(2000);
  sim.addPlayer(3000);

  const auto& players = sim.getPlayers();
  const auto& hands = sim.getHands();

  assert(players.size() == 3);
  assert(hands.size() == 3);

  assert(players[0].money == 1000);
  assert(players[1].money == 2000);
  assert(players[2].money == 3000);

  assert(players[0].handindex == 0);
  assert(players[1].handindex == 1);
  assert(players[2].handindex == 2);
}

void testStartHandDealsHoleCards() {
  Simulator sim;

  sim.addPlayer(1000);
  sim.addPlayer(1000);
  sim.addPlayer(1000);

  sim.startHand();

  assert(sim.getStreet() == Street::PreFlop);
  assert(sim.getPot() == 0);

  assert(sim.getHands().size() == 3);
  assert(sim.activePlayerCount() == 3);

  for (const Hand& hand : sim.getHands())
    assert(hand.getHoleCards().size() == 2);

  assert(sim.actingPlayerCount() == 3);
}

void testStartHandResetsPlayerState() {
  Simulator sim;

  for (int i = 0; i < 3; i++) {
    auto state = std::make_shared<PolicyState>();

    sim.addPlayer(
      1000,
      makePolicy(
        state,
        [](const DecisionContext& ctx) {
          if (ctx.toCall > 0)
            return Decision{Action::Call, ctx.toCall};

          return Decision{Action::Check, 0};
        }
      )
    );
  }

  sim.startHand();

  {
    CoutSilencer silence;
    sim.beginBettingRound();
  }

  sim.startHand();

  assert(sim.getPot() == 0);

  for (const Player& player : sim.getPlayers()) {
    assert(player.bet == 0);
    assert(player.totalBet == 0);
    assert(!player.folded);
    assert(!player.allIn);
  }
}

void testStartHandHandlesBrokePlayers() {
  Simulator sim;

  sim.addPlayer(1000);
  sim.addPlayer(1000);
  sim.addPlayer(0);

  sim.startHand();

  assert(sim.activePlayerCount() == 2);
  assert(sim.actingPlayerCount() == 2);

  assert(!sim.getPlayers()[0].folded);
  assert(!sim.getPlayers()[1].folded);
  assert(sim.getPlayers()[2].folded);

  assert(sim.getHands()[0].getHoleCards().size() == 2);
  assert(sim.getHands()[1].getHoleCards().size() == 2);
  assert(sim.getHands()[2].getHoleCards().empty());
}

void testStartHandRequiresTwoPlayersWithChips() {
  Simulator sim;

  sim.addPlayer(1000);
  sim.addPlayer(0);
  sim.addPlayer(0);

  bool threw = false;

  try {
    sim.startHand();
  } catch (const std::logic_error&) {
    threw = true;
  }

  assert(threw);
}

void testStartHandRejectsTooManyPlayers() {
  Simulator sim;

  for (int i = 0; i < 24; i++)
    sim.addPlayer(1000);

  bool threw = false;

  try {
    sim.startHand();
  } catch (const std::logic_error&) {
    threw = true;
  }

  assert(threw);
}

void testStreetProgression() {
  Simulator sim;

  sim.addPlayer(1000);
  sim.addPlayer(1000);

  sim.startHand();

  assert(sim.getStreet() == Street::PreFlop);

  assert(sim.dealNextStreet());
  assert(sim.getStreet() == Street::Flop);

  for (const Hand& hand : sim.getHands())
    assert(hand.getCommCards().size() == 3);

  assert(sim.dealNextStreet());
  assert(sim.getStreet() == Street::Turn);

  for (const Hand& hand : sim.getHands())
    assert(hand.getCommCards().size() == 4);

  assert(sim.dealNextStreet());
  assert(sim.getStreet() == Street::River);

  for (const Hand& hand : sim.getHands())
    assert(hand.getCommCards().size() == 5);

  assert(sim.dealNextStreet());
  assert(sim.getStreet() == Street::Showdown);

  for (const Hand& hand : sim.getHands())
    assert(hand.getCommCards().size() == 5);

  assert(!sim.dealNextStreet());
  assert(sim.getStreet() == Street::Showdown);
}

void testBettingRoundCallsAndChecks() {
  Simulator sim;

  std::vector<std::shared_ptr<PolicyState>> states(3);

  for (auto& state : states)
    state = std::make_shared<PolicyState>();

  for (int i = 0; i < 3; i++) {
    sim.addPlayer(
      1000,
      makePolicy(
        states[i],
        [](const DecisionContext& ctx) {
          if (ctx.toCall > 0)
            return Decision{Action::Call, ctx.toCall};

          return Decision{Action::Check, 0};
        }
      )
    );
  }

  sim.startHand();

  {
    CoutSilencer silence;
    sim.beginBettingRound();
  }

  assert(sim.getPot() == 30);

  for (const Player& player : sim.getPlayers()) {
    assert(player.totalBet == 10);
    assert(player.money == 990);
  }

  for (const auto& state : states)
    assert(state->contexts.size() == 1);

  bool foundCheck = false;

  for (const auto& state : states) {
    for (const auto& ctx : state->contexts) {
      if (ctx.toCall == 0)
        foundCheck = true;
    }
  }

  assert(foundCheck);
}

void testBettingRoundFoldLeavesOneActivePlayer() {
  Simulator sim;

  std::vector<std::shared_ptr<PolicyState>> states(3);

  for (auto& state : states)
    state = std::make_shared<PolicyState>();

  for (int i = 0; i < 3; i++) {
    sim.addPlayer(
      1000,
      makePolicy(states[i], foldDecision)
    );
  }

  sim.startHand();

  {
    CoutSilencer silence;
    sim.beginBettingRound();
  }

  assert(sim.activePlayerCount() == 1);
  assert(sim.actingPlayerCount() == 1);

  assert(sim.getPot() == 10);

  assert(!sim.getPlayers()[1].folded);

  assert(sim.getPlayers()[0].folded);
  assert(sim.getPlayers()[2].folded);
}

void testRevealHandsNotifiesPolicies() {
  Simulator sim;

  std::vector<std::shared_ptr<PolicyState>> states(3);

  for (auto& state : states)
    state = std::make_shared<PolicyState>();

  for (int i = 0; i < 3; i++) {
    sim.addPlayer(
      1000,
      makePolicy(
        states[i],
        [](const DecisionContext&) {
          return Decision{Action::Check, 0};
        }
      )
    );
  }

  sim.startHand();

  sim.revealHands();

  for (const auto& state : states) {
    assert(state->revealCalls == 1);
    assert(state->revealedPlayerIndices.size() == 3);
  }
}

void testRevealHandsExcludesFoldedPlayers() {
  Simulator sim;

  std::vector<std::shared_ptr<PolicyState>> states(3);

  for (auto& state : states)
    state = std::make_shared<PolicyState>();

  for (int i = 0; i < 3; i++) {
    sim.addPlayer(
      1000,
      makePolicy(states[i], foldDecision)
    );
  }

  sim.startHand();

  {
    CoutSilencer silence;
    sim.beginBettingRound();
  }

  sim.revealHands();

  for (const auto& state : states) {
    assert(state->revealCalls == 1);

    assert(state->revealedPlayerIndices.size() == 1);
    assert(state->revealedPlayerIndices[0] == 1);
  }
}

void testUncontestedPotDistribution() {
  Simulator sim;

  std::vector<std::shared_ptr<PolicyState>> states(3);

  for (auto& state : states)
    state = std::make_shared<PolicyState>();

  for (int i = 0; i < 3; i++) {
    sim.addPlayer(
      1000,
      makePolicy(states[i], foldDecision)
    );
  }

  sim.startHand();

  {
    CoutSilencer silence;
    sim.beginBettingRound();

    assert(sim.getPot() == 10);
    assert(sim.activePlayerCount() == 1);

    sim.distributePot();
  }

  assert(sim.getPot() == 0);
  assert(sim.getPlayers()[1].money == 1000);
  assert(sim.getPlayers()[0].money == 1000);
  assert(sim.getPlayers()[2].money == 1000);
}

void testPlayHandCompletesUncontestedHand() {
  Simulator sim;

  std::vector<std::shared_ptr<PolicyState>> states(3);

  for (auto& state : states)
    state = std::make_shared<PolicyState>();

  for (int i = 0; i < 3; i++) {
    sim.addPlayer(
      1000,
      makePolicy(states[i], foldDecision)
    );
  }

  {
    CoutSilencer silence;
    sim.playHand();
  }

  assert(sim.getPot() == 0);

  for (const Player& player : sim.getPlayers())
    assert(player.money == 1000);

  assert(sim.activePlayerCount() == 1);
}

void testRaiseReopensBettingForPreviousPlayers() {
  Simulator sim;

  std::vector<std::shared_ptr<PolicyState>> states(3);

  for (auto& state : states)
    state = std::make_shared<PolicyState>();

  sim.addPlayer(
    1000,
    makePolicy(states[0], [](const DecisionContext& ctx) {
      return Decision{Action::Call, ctx.toCall};
    })
  );

  sim.addPlayer(
    1000,
    makePolicy(states[1], [](const DecisionContext& ctx) {
      return Decision{Action::Call, ctx.toCall};
    })
  );

  sim.addPlayer(
    1000,
    makePolicy(states[2], [](const DecisionContext&) {
      return Decision{Action::Raise, 30};
    })
  );

  sim.startHand();

  {
    CoutSilencer silence;
    sim.beginBettingRound();
  }

  assert(sim.getPot() == 90);

  for (const Player& player : sim.getPlayers()) {
    assert(player.totalBet == 30);
    assert(player.money == 970);
  }

  assert(states[0]->contexts.size() == 1);
  assert(states[1]->contexts.size() == 1);
  assert(states[2]->contexts.size() == 1);
  assert(states[0]->contexts[0].toCall == 30);
  assert(states[1]->contexts[0].toCall == 20);
}

void testFoldedPlayerContributionRemainsInPot() {
  Simulator sim;

  std::vector<std::shared_ptr<PolicyState>> states(3);

  for (auto& state : states)
    state = std::make_shared<PolicyState>();

  sim.addPlayer(
    1000,
    makePolicy(states[0], [](const DecisionContext& ctx) {
      return Decision{Action::Call, ctx.toCall};
    })
  );

  sim.addPlayer(
    1000,
    makePolicy(states[1], foldDecision)
  );

  sim.addPlayer(
    1000,
    makePolicy(states[2], [](const DecisionContext&) {
      return Decision{Action::Raise, 50};
    })
  );

  sim.startHand();

  {
    CoutSilencer silence;
    sim.beginBettingRound();
  }

  assert(sim.getPlayers()[1].folded);
  assert(sim.getPlayers()[0].totalBet == 50);
  assert(sim.getPlayers()[1].totalBet == 10);
  assert(sim.getPlayers()[2].totalBet == 50);
  assert(sim.getPot() == 110);
  assert(sim.activePlayerCount() == 2);
}

void testMultipleContributionLevels() {
  Simulator sim;

  std::vector<std::shared_ptr<PolicyState>> states(3);

  for (auto& state : states)
    state = std::make_shared<PolicyState>();

  sim.addPlayer(
    1000,
    makePolicy(states[0], [](const DecisionContext&) {
      return Decision{Action::Raise, 100};
    })
  );

  sim.addPlayer(
    1000,
    makePolicy(states[1], [](const DecisionContext& ctx) {
      return Decision{Action::Call, ctx.toCall};
    })
  );

  sim.addPlayer(
    30,
    makePolicy(states[2], [](const DecisionContext&) {
      return Decision{Action::Allin, 0};
    })
  );

  sim.startHand();

  {
    CoutSilencer silence;
    sim.beginBettingRound();
  }

  const auto& players = sim.getPlayers();

  assert(players[0].totalBet == 100);
  assert(players[1].totalBet == 100);
  assert(players[2].totalBet == 30);

  assert(players[2].allIn);
  assert(players[2].money == 0);

  assert(sim.getPot() == 230);

  for (int i = 0; i < 4; i++)
    assert(sim.dealNextStreet());

  assert(sim.getStreet() == Street::Showdown);

  const int totalMoneyBefore =
    players[0].money +
    players[1].money +
    players[2].money +
    sim.getPot();

  {
    CoutSilencer silence;
    sim.distributePot();
  }

  const auto& after = sim.getPlayers();

  const int totalMoneyAfter =
    after[0].money +
    after[1].money +
    after[2].money +
    sim.getPot();

  assert(totalMoneyBefore == totalMoneyAfter);
  assert(sim.getPot() == 0);
  assert(after[2].money == 0 || after[2].money == 90);
}

void testSimulatorMain() {
  std::cout << "Running All Simulator Tests\n";

  testInitialState();
  testAddPlayers();

  testStartHandDealsHoleCards();
  testStartHandResetsPlayerState();
  testStartHandHandlesBrokePlayers();
  testStartHandRequiresTwoPlayersWithChips();
  testStartHandRejectsTooManyPlayers();

  testStreetProgression();

  testBettingRoundCallsAndChecks();
  testBettingRoundFoldLeavesOneActivePlayer();

  testRevealHandsNotifiesPolicies();
  testRevealHandsExcludesFoldedPlayers();

  testUncontestedPotDistribution();

  testPlayHandCompletesUncontestedHand();
  testRaiseReopensBettingForPreviousPlayers();
  testFoldedPlayerContributionRemainsInPot();
  testMultipleContributionLevels();
}