#include <iostream>
#include <cassert>
#include "ai/Player.h"

void testPlayerConstructor() {
  Player player(1000, 2, nullptr);

  assert(player.money == 1000);
  assert(player.handindex == 2);
  assert(player.policy == nullptr);

  assert(player.bet == 0);
  assert(player.totalBet == 0);
  assert(player.folded == false);
  assert(player.allIn == false);
}

void testPlayerAllIn() {
  Player player(500, 0, nullptr);

  player.bet = 100;
  player.actDecision({Action::Allin, 0});

  assert(player.money == 0);
  assert(player.bet == 600);
  assert(player.allIn);
}

void testPlayerFold() {
  Player player(1000, 0, nullptr);

  player.actDecision({Action::Fold, 0});

  assert(player.folded);
  assert(player.money == 1000);
  assert(player.bet == 0);
}

void testPlayerResetForHand() {
  Player player(1000, 0, nullptr);

  player.bet = 200;
  player.totalBet = 500;
  player.folded = true;
  player.allIn = true;

  player.resetForHand();

  assert(player.bet == 0);
  assert(player.totalBet == 0);
  assert(!player.folded);
  assert(!player.allIn);

  player.money = 0;
  player.bet = 100;
  player.totalBet = 300;
  player.folded = false;
  player.allIn = true;

  player.resetForHand();

  assert(player.bet == 0);
  assert(player.totalBet == 0);
  assert(player.folded);
  assert(!player.allIn);
}

void testPlayerResetPreservesMoney() {
  Player player(750, 0, nullptr);

  player.bet = 200;
  player.totalBet = 400;
  player.folded = true;
  player.allIn = true;

  player.resetForHand();

  assert(player.money == 750);
  assert(player.bet == 0);
  assert(player.totalBet == 0);
  assert(!player.folded);
  assert(!player.allIn);
}

void testPlayerCanAct() {
  Player player(1000, 0, nullptr);

  assert(player.canAct());

  player.folded = true;
  assert(!player.canAct());

  player.folded = false;
  player.allIn = true;
  assert(!player.canAct());

  player.allIn = false;
  player.money = 0;
  assert(!player.canAct());

  player.money = 100;
  assert(player.canAct());
}

void testPlayerActDecision() {
  Player player(1000, 0, nullptr);

  player.actDecision({Action::None, 0});
  assert(player.money == 1000);

  player.actDecision({Action::Check, 0});
  assert(player.money == 1000);

  player.actDecision({Action::Call, 100});
  assert(player.money == 900);
  assert(player.bet == 100);

  player.actDecision({Action::Raise, 200});
  assert(player.money == 700);
  assert(player.bet == 300);

  player.actDecision({Action::Fold, 0});
  assert(player.folded);

  player.actDecision({Action::Allin, 700});
  assert(player.money == 0);
  assert(player.bet == 1000);
  assert(player.allIn);
}

void testPlayersMain(){
  std::cout << "Running All Player (No Policy) Tests\n";

  testPlayerConstructor();
  testPlayerAllIn();
  testPlayerFold();
  testPlayerResetForHand();
  testPlayerResetPreservesMoney();
  testPlayerCanAct();
  testPlayerActDecision();
}