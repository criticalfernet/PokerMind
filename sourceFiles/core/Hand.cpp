#include "Hand.h"

Hand::Hand(){
  folded = false;
  holeCards.reserve(2);
  CommCards.reserve(5);
}

Hand::Hand(const std::vector<Card>& hole, const std::vector<Card>& comm) : Hand(){
  holeCards = hole;
  CommCards = comm;
}

const std::vector<Card>& Hand::getHoleCards() const{
  return holeCards;
}

const std::vector<Card>& Hand::getCommCards() const{
  return CommCards;
}

uint8_t Hand::getHoleCardsCount() const{
  return holeCards.size();
}

uint8_t Hand::getCommCardsCount() const{
  return CommCards.size();
}

bool Hand::completeHoleCards() {
  return holeCards.size() == 2;
}

void Hand::addHoleCard(const Card& card){
  if (holeCards.size() < 2) holeCards.push_back(card);
}

void Hand::addCommCard(const Card& card){
  if (CommCards.size() < 5) CommCards.push_back(card);
}

bool Hand::getFolded() const{
  return folded;
}

void Hand::fold() {
  folded = true;
}