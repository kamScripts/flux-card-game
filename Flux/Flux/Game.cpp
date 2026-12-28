#include "Game.h"

#include <iostream>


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
		std::cout << "Enter player name: ";
		std::cin >> name2;
	} else
	{
		isComputerPlaying = false;
		std::cout << "Enter player name: ";
		std::cin >> name2;
	}

	players_.emplace_back(std::make_unique<Player>(name1, isComputerPlaying));
	players_.emplace_back(std::make_unique<Player>(name2));

	for (auto iter = players_.begin(); iter != players_.end(); ++iter)
	{
		std::cout << (*iter)->getName() << " joined a game\n";
	}

}
