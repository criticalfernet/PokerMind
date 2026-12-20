#pragma once

#include "DecisionPolicy.h"

class HumanPolicy : public DecisionPolicy {
public:
  Decision decide(const DecisionContext& ctx) override;
};

int readInt();
void printOptions();
void PrintStats(const DecisionContext& ctx);
Action askMove(const DecisionContext& ctx);
Decision play(Action move, const DecisionContext& ctx);