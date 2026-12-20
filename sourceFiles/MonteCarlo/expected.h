#pragma once

#include <vector>
#include "core/Hand.h"

struct ExpectedReturn {
  double equity;
  double value;
  double netValue;
  double breakEven;
  bool profit;
};

ExpectedReturn expectedReturn(int totalPLayers, const Hand& hand, int pot, int toCall, int totalBet, const std::vector<double>& weights = {});
double expectedRaise(double probability,double pStrong, int pot,int toCall, int x,int opponents, double foldBase = 0.6);