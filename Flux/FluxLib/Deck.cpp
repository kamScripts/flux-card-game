#include "Deck.h"

#include <iostream>
#include <random>

Deck::Deck()
{
	cards.reserve(50);
	played.reserve(40);// Both players must have 10 card in each round, so max-size is deck.size-10
	createDeck();
	shuffleCards();
}

void Deck::createDeck()
{
	cards.clear();
	// Iterate over enum classes to construct a Card
	for (int i = 0; i< static_cast<int>(suits_size::size); ++i)
	{
		for (int j = 0; j< static_cast<int>(values_size::size); ++j)
		{
			for (int h = 0; h < static_cast<int>(charge_size::size); ++h)
			{
				Flux_suit s = static_cast<Flux_suit>(i);
				Flux_value v = static_cast<Flux_value>(j);
				Flux_charge c = static_cast<Flux_charge>(h);
				cards.push_back(std::make_unique<Card>(s, v, c));
			}
		}
	}
}
//
void Deck::shuffleCards()
{
	std::random_device rd;
	std::mt19937 gen{ rd() };
	std::ranges::shuffle(cards, gen);
}

void Deck::deal(Hand& aHand)
{
	if (cards.empty())
	{
		refill();
	} else
	{
		aHand.add(std::move(cards.back()));
		cards.pop_back();
	}
}


void Deck::printDeck(bool flip)
{
	std::vector<std::unique_ptr<Card>>::const_iterator pCard;
	std::cout << "Deck size: " << cards.size() << "\n";
	for (pCard = cards.begin(); pCard != cards.end(); ++pCard)
	{	
		if (flip)
		{
			(*pCard)->flip();
		}
		std::cout << *(*pCard) << "\n";
	}
}

void Deck::refill()
{
	if (played.empty())
	{
		return;
	} 
	
	for (auto& card : played)
	{
		cards.push_back(std::move(card));
	}
	played.clear();
	shuffleCards();
	
}

void Deck::collect(std::unique_ptr<Card> pCard)
{
	if (pCard)
	{
		played.push_back(std::move(pCard));
	}
}
