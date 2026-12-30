// Flux.cpp : This file contains the 'main' function. Program execution begins and ends there.


#include <iostream>

#include "Card.h"
#include "Deck.h"
#include "Game.h"
#include "Hand.h"


int main()
{
    auto g = Game();
    g.play();
    std::cout << "Game finished. See you next time!";

    return EXIT_SUCCESS;
}
//Overloads stream insertion operator to print Card string.
std::ostream& operator<<(std::ostream& os, const Card& aCard)
{
	if (aCard.getIsFaceUp())
    {
	    const std::string charge[] = {"Negative", "Positive"};
	    constexpr char value[] = {'A', 'B', 'C', 'D', 'E'};
	    const std::string suit[] = {"Mercury", "Venus", "Mars", "Jupiter", "Saturn"};
	    os << value[static_cast<int>(aCard.getValue())] << "-" << suit[static_cast<int>(aCard.getSuit())]
    	   << "-" << charge[static_cast<int>(aCard.getCharge())];
    }
    else
    {
	    constexpr int blanks[] = {1,7,8};
	    constexpr char faceDown = 'X';
	    os << std::string(blanks[0], faceDown) << "-" << std::string(blanks[1], faceDown) << "-"
    	   << std::string(blanks[2], faceDown);
    }

    return os;
}
//Overloads stream insertion operator to print Hand string.
std::ostream& operator<<(std::ostream& os, const Hand& aHand)
{
    if (aHand.cards.empty())
    {
        os << "<empty>";
    } else
    {
        std::vector<std::unique_ptr<Card>>::const_iterator pCard;
        os << "\t| ";
        for (pCard = aHand.cards.begin(); pCard != aHand.cards.end(); ++pCard)
        {
            os  << *(*pCard) << " | ";
        }
    }
    return os;
}
