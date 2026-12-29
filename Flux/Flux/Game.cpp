#include "Game.h"

#include <iostream>

Game::Game()
{
	registerPlayers();
	for (auto iter = players_.cbegin(); iter != players_.cend(); ++iter)
	{
		

	}
	scores_.displayBoard();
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

