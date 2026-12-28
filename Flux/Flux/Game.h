#pragma once
#include <vector>

#include "Deck.h"
#include "Player.h"

class Game
{
public:
	Game() {};
	void play();
	void registerPlayers();
private:
	std::vector<std::unique_ptr<Player>> players_;
	Deck fluxDeck;
	void playRound();
};

