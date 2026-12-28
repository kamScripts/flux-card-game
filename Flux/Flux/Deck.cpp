#include "Deck.h"

#include <iostream>

Deck::Deck()
{
	cards.reserve(50);
	createDeck();
}

void Deck::createDeck()
{
	cards.clear();
	// Iterate over enum classes to construct a Card
	for (int i = 0; i<5; ++i)
	{
		for (int j = 0; j<5; ++j)
		{
			for (int h = 0; h < 2; ++h)
			{
				Flux_suit s = static_cast<Flux_suit>(i);
				Flux_value v = static_cast<Flux_value>(j);
				Flux_charge c = static_cast<Flux_charge>(h);

				cards.push_back(std::make_unique<Card>(s, v, c));
			}
		}
	}
}

void Deck::printDeck()
{
	std::vector<std::unique_ptr<Card>>::const_iterator pCard;
	std::cout << "Deck size: " << cards.size() << "\n";
	for (pCard = cards.begin(); pCard != cards.end(); ++pCard)
	{	
		(*pCard)->flip();
		std::cout << *(*pCard) << "\n";
	}
}
