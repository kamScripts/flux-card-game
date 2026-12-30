// Flux.cpp : This file contains the 'main' function. Program execution begins and ends there.


#include <iostream>

#include "Game.h"



int main()
{
    auto g = Game();
    g.play();
    std::cout << "Game finished. See you next time!";

    return EXIT_SUCCESS;
}

