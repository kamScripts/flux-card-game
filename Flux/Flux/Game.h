#pragma once
#include <vector>

#include "Deck.h"
#include "Player.h"
#include "ScoreBoard.h"

class Game
{
public:
	Game();
	void play();
	
private:
	Deck fluxDeck_;
	ScoreBoard scores_;

	std::vector<std::unique_ptr<Player>> players_;	
	void playRound(int roundNo);
	void registerPlayers();
};

