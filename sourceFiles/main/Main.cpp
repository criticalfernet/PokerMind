#include "iostream"
#include "simulator.h"
#include "ai/aiPolicy.h"

using namespace std;

void runTests();

void clearScreen() {
  cout << "\033[2J\033[H";
  cout.flush();
}

int playGame() {
  int numPlayers = 3;
  Simulator sim;

  for(int i = 0; i < numPlayers; i++) {
    sim.addPlayer(500, std::make_unique<AIPolicy>());
  }

  for(int i = 0; i <1000; i++){
    clearScreen();
    sim.playHand();

    for (Player& player : sim.getPlayers()) {
      if (player.money == 0)
        player.money += 500;
    }
  }
  return 0;
}

int main(){
  runTests();
  // playGame();

  return 0;
}