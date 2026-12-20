#include "iostream"
#include "simulator.h"
#include "ai/humanPolicy.h"

using namespace std;

void runTests();

int playGame() {
  int numPlayers = 3;
  Simulator sim;

  for(int i = 0; i < numPlayers; i++) {
    sim.addPlayer(500, std::make_unique<HumanPolicy>());
  }

  sim.playHand();
  return 0;
}

int main(){
  runTests();  
  // playGame();

  return 0;
}