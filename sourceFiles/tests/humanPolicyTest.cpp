#include <sstream>
#include <iostream>
#include <cassert>

#include "ai/humanPolicy.h"

Action runAskMove(const DecisionContext& ctx, const std::string& inputText) {
  std::istringstream input(inputText);
  std::ostringstream output;

  auto* oldCin = std::cin.rdbuf(input.rdbuf());
  auto* oldCout = std::cout.rdbuf(output.rdbuf());

  Action result = askMove(ctx);

  std::cin.rdbuf(oldCin);
  std::cout.rdbuf(oldCout);

  std::cin.clear();
  return result;
}

void testHumanPolicyValidActions() {
  DecisionContext ctx;
  ctx.canPlay = true;
  ctx.money = 1000;
  ctx.toCall = 100;

  assert(runAskMove(ctx, "0\n") == Action::Allin);
  assert(runAskMove(ctx, "1\n") == Action::Raise);
  assert(runAskMove(ctx, "2\n") == Action::Call);
  assert(runAskMove(ctx, "4\n") == Action::Fold);

  ctx.toCall = 0;
  assert(runAskMove(ctx, "3\n") == Action::Check);
}

void testHumanPolicyCannotPlay() {
  DecisionContext ctx;
  ctx.canPlay = false;

  assert(runAskMove(ctx, "0\n") == Action::None);
}

void testHumanPolicyInvalidActions() {
  DecisionContext ctx;
  ctx.canPlay = true;
  ctx.money = 100;
  ctx.toCall = 100;

  assert(runAskMove(ctx, "1\n4\n") == Action::Fold);

  ctx.toCall = 0;
  assert(runAskMove(ctx, "2\n3\n") == Action::Check);

  ctx.money = 50;
  ctx.toCall = 100;
  assert(runAskMove(ctx, "2\n4\n") == Action::Fold);

  ctx.toCall = 100;
  assert(runAskMove(ctx, "3\n4\n") == Action::Fold);

  assert(runAskMove(ctx, "99\n4\n") == Action::Fold);
}

void testHumanPolicyBoundaries() {
  DecisionContext ctx;
  ctx.canPlay = true;

  ctx.money = 100;
  ctx.toCall = 100;
  assert(runAskMove(ctx, "2\n") == Action::Call);

  ctx.money = 101;
  assert(runAskMove(ctx, "1\n") == Action::Raise);

  ctx.money = 100;
  assert(runAskMove(ctx, "1\n4\n") == Action::Fold);
}

void testHumanPolicyMain(){
  std::cout << "Running All Human Policy Tests\n";

  testHumanPolicyValidActions();
  testHumanPolicyCannotPlay();
  testHumanPolicyInvalidActions();
  testHumanPolicyBoundaries();
}