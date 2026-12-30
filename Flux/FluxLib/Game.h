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
	void playRound(int roundNo, Player& p1, Player& p2);
	std::unique_ptr<Card> chooseCard(Player& player, int rNo);
	int get_distance(const Card& card1, const Card& card2);
	Player* resolveRound(const Card& card1, const Card& card2, Player& p1, Player& p2, int roundNo);
	void registerPlayers();
};

