#pragma once
#include <memory>
#include <vector>
#include <iosfwd>
#include "Card.h"

class Hand
{
	friend std::ostream& operator<<(std::ostream& os, const Hand& aHand);
public:
	Hand() { cards.reserve(5); }
	void add(std::unique_ptr<Card> pCard) { cards.push_back(std::move(pCard)); }
	void flipCards();
	void clear() { cards.clear(); }
	
	std::unique_ptr<Card> takeCard(int index);
private:
	std::vector<std::unique_ptr<Card>> cards;
};

