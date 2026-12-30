#include "Hand.h"
#include <ostream>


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

//Overloads stream insertion operator to print Hand string.
std::ostream& operator<<(std::ostream& os, const Hand& aHand)
{
    if (aHand.cards.empty())
    {
        os << "<empty>";
    }
    else
    {
        std::vector<std::unique_ptr<Card>>::const_iterator pCard;
        os << "\t| ";
        for (pCard = aHand.cards.begin(); pCard != aHand.cards.end(); ++pCard)
        {
            os << *(*pCard) << " | ";
        }
    }
    return os;
}