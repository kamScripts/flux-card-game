#include "Hand.h"


std::unique_ptr<Card> Hand::takeCard(std::size_t index)
{
	std::unique_ptr<Card> pCard = std::move(cards[index]);
	cards.erase(cards.begin() + index);
	return pCard;
}

void Hand::flipCards()
{
	std::vector<std::unique_ptr<Card>>::const_iterator pCard;
	for (pCard = cards.begin(); pCard != cards.end(); ++pCard)
	{
		(*pCard)->flip();
	}
}
