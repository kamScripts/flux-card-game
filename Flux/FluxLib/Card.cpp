#include "Card.h"
#include <ostream>
#include <string>


//Overloads stream insertion operator to print Card string.
std::ostream& operator<<(std::ostream& os, const Card& aCard)
{
	if (aCard.getIsFaceUp())
	{
		const std::string charge[] = { "Negative", "Positive" };
		constexpr char value[] = { 'A', 'B', 'C', 'D', 'E' };
		const std::string suit[] = { "Mercury", "Venus", "Mars", "Jupiter", "Saturn" };
		os << value[static_cast<int>(aCard.getValue())] << "-" << suit[static_cast<int>(aCard.getSuit())]
			<< "-" << charge[static_cast<int>(aCard.getCharge())];
	}
	else
	{
		constexpr int blanks[] = { 1,7,8 };
		constexpr char faceDown = 'X';
		os << std::string(blanks[0], faceDown) << "-" << std::string(blanks[1], faceDown) << "-"
			<< std::string(blanks[2], faceDown);
	}

	return os;
}