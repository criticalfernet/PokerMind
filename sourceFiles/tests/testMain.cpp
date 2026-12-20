#include <iostream>

void coreTestsMain();
void evaluatorTestsMain();
void testBestHandsMain();
void testProbabilityMain();
void testPlayersMain();
void testHumanPolicyMain();
void testSimulatorMain();
void testExpectedMain();

void runTests(){  
  coreTestsMain();
  evaluatorTestsMain();
  testBestHandsMain();
  testProbabilityMain();
  testPlayersMain();
  testHumanPolicyMain();
  testSimulatorMain();
  testExpectedMain();
  
  std::cout << "All test passed!! \n";
}