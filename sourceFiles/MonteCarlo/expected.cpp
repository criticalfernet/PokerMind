#include "expected.h"
#include "probability.h"

ExpectedReturn expectedReturn(int totalPLayers, const Hand& hand, int pot, int toCall, int totalBet, const std::vector<double>& weights) {
  int sims = 1'000'000;
  toCall = std::max(0, toCall);

  const double probability = monteCarloPartial(totalPLayers,hand,sims,weights);

  const double expectedValue = probability*pot - (1.0 - probability)*toCall;
  const double netExpectedValue = expectedValue - totalBet;

  const double breakEven = static_cast<double>(toCall) / (pot+toCall);

  return {probability, expectedValue, netExpectedValue, breakEven, expectedValue > 0.0};
}

constexpr double RAISE_FOLD_FACTOR = 0.5;

double expectedRaise(double probability,double pStrong, int pot,int toCall, int x,int opponents, double foldBase){
  if (probability < 0.0 || probability > 1.0 ||
      pStrong < 0.0 || pStrong > 1.0 ||
      foldBase < 0.0 || foldBase > 1.0 ||
      pot < 0 || toCall < 0 || x < 0 ||
      opponents < 1) {
    throw std::invalid_argument("Invalid expectedRaise arguments");
  }

  const int investment = toCall + x;
  if (investment == 0) return 0.0;

  const double sizeFrac = static_cast<double>(x) / (pot+x);
  const double perOpp = std::clamp(foldBase * sizeFrac*RAISE_FOLD_FACTOR, 0.0, 1.0);
  const double fold = std::pow(perOpp, opponents);

  const double evFold = pot - investment;
  if (fold >= 1.0) return evFold;
 
  const double pCalled  = probability + (pStrong - probability)*sizeFrac*sizeFrac;
  
  const double callers = opponents * (1.0 - perOpp) / (1.0 - fold);
  const double evCalled = pCalled*(pot + callers * x) - (1.0 - pCalled)*investment;

  return fold*evFold + (1.0 - fold)*evCalled;
}