#pragma once
#include <iostream>
#include <vector>
#include "Deck.h"
#include "Player.h"
#include "ScoreBoard.h"


namespace FluxTest
{
	class GameTest;
}

class Game
{
	//to call Game private methods from the unit test.
	friend class FluxTest::GameTest;
public:
	Game();
	void play();
	
private:
	Deck fluxDeck_;
	ScoreBoard scores_;
	std::vector<std::unique_ptr<Player>> players_;	
	void play_round(int round_no, Player& p1, Player& p2);	
	static int get_distance(const Card& card1, const Card& card2);
	static Player* resolveRound(const Card& card1, const Card& card2, Player& p1, Player& p2, int roundNo);
	static std::unique_ptr<Card> computer_move(Player& player, int round_no);
	static std::unique_ptr<Card> chooseCard(Player& player, int round_no, std::istream& in = std::cin, std::ostream& out = std::cout);
	void register_players();
};

