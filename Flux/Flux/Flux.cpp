// Flux.cpp : This file contains the 'main' function. Program execution begins and ends there.


#include <ostream>

#include "Game.h"



int main()
{
	try {
		auto g = Game();
		g.play();
		std::cout << "Game finished. See you next time!";
		return EXIT_SUCCESS;
	} catch (std::exception& e)
	{
		std::cerr << e.what();
		return EXIT_FAILURE;
	}
}

