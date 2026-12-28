#pragma once
#include <memory>
#include <vector>

#include "Card.h"

class Hand
{
public:
	Hand() { cards.reserve(7); }
	void add(std::unique_ptr<Card> pCard) { cards.push_back(std::move(pCard)); }	
	void clear() { cards.clear(); }
	std::unique_ptr<Card> takeCard(int index);
private:
	std::vector<std::unique_ptr<Card>> cards;
};

