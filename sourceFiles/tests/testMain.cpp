#include <iostream>

void coreTestsMain();
void evaluatorTestsMain();
void testBestHandsMain();
void testProbabilityMain();
void testPlayersMain();
void testHumanPolicyMain();
void testSimulatorMain();
void testExpectedMain();
void testAIpolicyMain();

void runTests(){  
  coreTestsMain();
  evaluatorTestsMain();
  testBestHandsMain();
  testProbabilityMain();
  testPlayersMain();
  testHumanPolicyMain();
  testSimulatorMain();
  testExpectedMain();
  testAIpolicyMain();
  
  std::cout << "All test passed!! \n";
}