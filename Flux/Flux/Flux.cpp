// Flux.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>

#include "Card.h"
#include "Deck.h"
#include "Hand.h"


int main()
{
    Card c = Card(Flux_suit::JUPITER, Flux_value::B, Flux_charge::NEGATIVE);
    
    Hand h = Hand();
    h.add(std::make_unique<Card>(Card(Flux_suit::JUPITER, Flux_value::B, Flux_charge::NEGATIVE)));
    h.add(std::make_unique<Card>(Card(Flux_suit::MARS, Flux_value::B, Flux_charge::POSITIVE)));
    std::cout << c << "\n";
    c.flip();
    std::cout << c << "\n";
    h.flipCards();
    std::cout << h;

    Deck d = Deck();
    d.printDeck();
    return EXIT_SUCCESS;
}

std::ostream& operator<<(std::ostream& os, const Card& aCard)
{
	if (aCard.getIsFaceUp())
    {
	    const std::string charge[] = {"Negative", "Positive"};
	    const char value[] = {'A', 'B', 'C', 'D', 'E'};
	    const std::string suit[] = {"Mercury", "Venus", "Mars", "Jupiter", "Saturn"};
	    os << value[static_cast<int>(aCard.getValue())] << "-" << suit[static_cast<int>(aCard.getSuit())]
    	   << "-" << charge[static_cast<int>(aCard.getCharge())];
    }
    else
    {
	    const int blanks[] = {1,7,8};
	    const char faceDown = 'X';
	    os << std::string(blanks[0], faceDown) << "-" << std::string(blanks[1], faceDown) << "-"
    	   << std::string(blanks[2], faceDown);
    }

    return os;
}
std::ostream& operator<<(std::ostream& os, const Hand& aHand)
{
    if (aHand.cards.empty())
    {
        os << "<empty>";
    } else
    {
        std::vector<std::unique_ptr<Card>>::const_iterator pCard;
        os << "| ";
        for (pCard = aHand.cards.begin(); pCard != aHand.cards.end(); ++pCard)
        {
            os << *(*pCard) << " | ";
        }
    }
    return os;
}
