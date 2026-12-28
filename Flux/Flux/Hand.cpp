#include "Hand.h"


std::unique_ptr<Card> Hand::takeCard(int index)
{
	std::unique_ptr<Card> pCard = std::move(cards[index]);
	cards.erase(cards.begin() + index);
	return pCard;
}
