#pragma once
#include <iostream>
#include <vector>
#include "Deck.h"
#include "Player.h"
#include "ScoreBoard.h"


namespace FluxTest
{
	class FluxTest;
}

class Game
{
	//to call Game private methods from the unit test.
	friend class FluxTest::FluxTest;
public:
	Game();
	void play();
	
private:
	Deck fluxDeck_;
	ScoreBoard scores_;
	std::vector<std::unique_ptr<Player>> players_;	
	void playRound(int roundNo, Player& p1, Player& p2);	
	static int get_distance(const Card& card1, const Card& card2);
	static Player* resolveRound(const Card& card1, const Card& card2, Player& p1, Player& p2, int roundNo);
	static std::unique_ptr<Card> chooseCard(Player& player, int rNo, std::istream& in = std::cin, std::ostream& out = std::cout);
	void registerPlayers();
};

