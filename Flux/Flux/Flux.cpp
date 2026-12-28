// Flux.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>

#include "Card.h"

int main()
{
    Card c = Card(Flux_suit::JUPITER, Flux_value::B, Flux_charge::NEGATIVE);
    
    std::cout << static_cast<int>(c.getCharge()) << "\n";
    return EXIT_SUCCESS;
}


