#include "Game.h"

#include <iostream>

Game::Game()
{
	registerPlayers();
}

void Game::registerPlayers()
{
	bool isComputerPlaying = true;
	std::string name1;
	std::string name2;

	std::string userInput;

	while (userInput != "y" && userInput != "n" && userInput != "Y" && userInput != "N")
	{
		std::cout << "Would you like to play against Computer? (y/n): ";
		std::cin >> userInput;
		std::cout << '\n';
	}
	
	if (userInput == "y" || userInput == "Y")
	{
		name1 = "Computer";
		scores_.registerPlayer((name1));
	} else
	{
		isComputerPlaying = false;
		std::cout << "Enter player name: ";
		std::cin >> name1;
		while (!scores_.registerPlayer(name1))
		{
			std::cout << "Name in use. please select new name: ";
			std::cin >> name1;
			
		}
		std::cout << "Welcome " << name1 << "!\n";
	}
	std::cout << "Enter player name: ";
	std::cin >> name2;
	while (!scores_.registerPlayer(name2))
	{
		std::cout << "Name in use. please select new name: ";
		std::cin >> name2;
	}
	std::cout << "Welcome " << name2 << "!\n";

	players_.emplace_back(std::make_unique<Player>(name1, isComputerPlaying));
	players_.emplace_back(std::make_unique<Player>(name2));
}

void Game::playRound(int roundNo)
{
	//Stage 1
	std::unique_ptr<Card> p1Card;
	std::unique_ptr<Card> p2Card;
	// Reference to both players
	Player& p1 = *players_.at(0);
	Player& p2 = *players_.at(1);

	
	//TODO: reconsider enclosing revealing cards into a func
	if (p1.isPC())
	{
		std::cout << p1 << '\n'; //Print opponent hand facing down.
		
				// TODO: implement computer move
		p1Card = p1.takeCard(0);
		p1Card->flip();
		std::cout << p1.getName() << " played: \n" << p1Card << '\n';
		
	}
	else
	{	
		p1.flipCards();	 //Reveal user hand	
		std::cout << p1.getName() << ":\n" << p1 ;

		int user1Move;
		std::cout << p1.getName() << ", which card would you like to play? (1-5): ";
		std::cin >> user1Move;
		p1Card = p1.takeCard(user1Move);
	}
	p2.flipCards();	 //Reveal user hand	
	std::cout << p2.getName() << ":\n" << p1;

	int user2Move;
	std::cout << p2.getName() << ", which card would you like to play? (1-5): ";
	std::cin >> user2Move;
	p2Card = p2.takeCard(user2Move);
	// Cast enumeration class to int.
	int p1Value = static_cast<int>(p1Card->getValue());
	int p2Value = static_cast<int>(p1Card->getValue());
	// increment values on even and decrement on odd  rounds and test early return conditions.
	if (roundNo  % 2 > 0)
	{	
		
		--p1Value;
		--p2Value;
		if (p1Value < 1 && p2Value < 1)
		{
			std::cout << "DRAW! proceeding to the next round... \n";
			return;
		}
		if (p1Value < 1)
		{
			std::cout << p2.getName() << " wins  round " << roundNo << "\n";
			scores_.addPoint(p2.getName());
			return;
		}
		if (p2Value < 1)
		{
			std::cout << p1.getName() << " wins  round " << roundNo << "\n";
			scores_.addPoint(p1.getName());
			return;
		}
	} else
	{
		++p1Value;
		++p2Value;
		if (p1Value > 4 && p2Value > 4)
		{
			std::cout << "DRAW! proceeding to the next round... \n";
			return;
		}
		if (p1Value > 4)
		{
			std::cout << p2.getName() << " wins  round " << roundNo << "\n";
			scores_.addPoint(p2.getName());
			return;
		}
		if (p2Value > 4)
		{
			std::cout << p1.getName() << " wins  round " << roundNo << "\n";
			scores_.addPoint(p1.getName());
			return;
		}
	}
	// Update played cards values.
	p1Card->setValue(static_cast<Flux_value>(p1Value));
	p1Card->setValue(static_cast<Flux_value>(p1Value));

	//Stage 2
	std::cout << p1.getName() << ": " << p1Card << '\n';
	std::cout << "\tVS\n";
	std::cout << p2.getName() << ": " << p2Card << '\n';
	const int diff = static_cast<int>(p1Card->getSuit()) - static_cast<int>(p2Card->getSuit());
	const int distance = (diff +5) % 5;

	if (distance > 0)
	{
		std::cout << p1.getName() << " gains bonus points\n";
		p1Value += distance;
	} else if (distance < 0)
	{
		std::cout << p2.getName() << " gains bonus points\n";
		p2Value += -(distance);
	} else
	{
		std::cout << "DRAW!\n";
	}
	std::cout << "Proceeding to stage 3...";

	p1Card->setValue(static_cast<Flux_value>(p1Value));
	p1Card->setValue(static_cast<Flux_value>(p1Value));

	//Stage 3
	std::cout << p1.getName() << ": " << p1Card << '\n';
	std::cout << "\tVS\n";
	std::cout << p2.getName() << ": " << p2Card << '\n';

	p1Value > p2Value ? scores_.addPoint(p1.getName()) : scores_.addPoint(p2.getName());
	scores_.displayBoard();

}

void Game::play()
{
	for (int i=0; i<5; i++)
	{
		fluxDeck_.deal(*players_.at(0));
		fluxDeck_.deal(*players_.at(1));
	}
	int round_count = 1;
	while (round_count < 5)
	{
		std::cout << "Round no." << round_count << '\n';
		playRound(round_count++);
	}

}
