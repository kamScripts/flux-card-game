#pragma once
#include <memory>
#include <vector>

#include "Card.h"
#include "Hand.h"

class Deck
{
public:
	Deck();
	void shuffle();
	void createDeck();
	void deal(Hand& aHand);
	void refill(std::vector<std::unique_ptr<Card>> usedCards);
	void printDeck();
private:
	std::vector<std::unique_ptr<Card>> cards;
};

