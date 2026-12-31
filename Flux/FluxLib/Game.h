#pragma once
#include <iostream>
#include <vector>
#include "Deck.h"
#include "Player.h"
#include "ScoreBoard.h"


namespace FluxTest
{
	class GameTest;
	class ComputerMovesTest;
}

class Game
{
	//to call Game private methods from the unit test.
	friend class FluxTest::GameTest;
	friend class FluxTest::ComputerMovesTest;

public:
	Game();
	static std::string read_token();
	static char my_to_lower(char ch);
	void play();

private:
	Deck fluxDeck_;
	ScoreBoard scores_;
	std::vector<std::unique_ptr<Player>> players_;
	void play_round(int round_no, Player& p1, Player& p2);
	static int suit_bonus(const Card& card1, const Card& card2);
	static Player* resolve_round(const Card& card1, const Card& card2, Player& p1, Player& p2, int round_no);
	static std::unique_ptr<Card> computer_move(Player& player, int round_no);
	static std::unique_ptr<Card> read_card_no(Player& player, std::istream& in);
	static std::unique_ptr<Card> select_card(Player& player, int round_no, std::istream& in = std::cin);
	static std::array<std::string, 2> get_player_names();
	void register_players();

	inline static const std::string COMPUTER = "Computer" ;
};
