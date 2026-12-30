#include "Game.h"

#include <iostream>
#include <utility>

Game::Game()
{
	registerPlayers();
}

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
		scores_.registerPlayer((name1));
	} else
	{
		isComputerPlaying = false;
		std::cout << "Enter player name: ";
		std::cin >> name1;
		while (!scores_.registerPlayer(name1))
		{
			std::cout << "Name in use. please select new name: ";
			std::cin >> name1;
			if (std::cin.eof())
			{
				std::cerr << "Input ended unexpectedly.\n";
				std::exit(EXIT_FAILURE);
			}
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		}
		std::cout << "\n\tWelcome " << name1 << "!\n";
	}
	std::cout << "Enter player name: ";
	std::cin >> name2;
	while (!scores_.registerPlayer(name2))
	{
		std::cout << "Name in use. please select new name: ";
		std::cin >> name2;
		if (std::cin.eof())
		{
			std::cerr << "Input ended unexpectedly.\n";
			std::exit(EXIT_FAILURE);
		}
		std::cin.clear();
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
	}
	std::cout << "\n\tWelcome " << name2 << "!\n";

	players_.emplace_back(std::make_unique<Player>(name1, isComputerPlaying));
	players_.emplace_back(std::make_unique<Player>(name2));
}

void Game::playRound(int roundNo, Player& p1, Player& p2)
{

	auto card1 = chooseCard(p1, roundNo);
	auto card2 = chooseCard(p2, roundNo);
	card1->flip();
	card2->flip();
	std::cout << p1.getName() << ": " << *card1 << "\n\tVS\n";
	std::cout << p2.getName() << ": " << *card2 << '\n';

	if (Player* winner = resolveRound(*card1, *card2, p1, p2, roundNo))
	{
		std::cout << winner->getName() << " wins round " << roundNo << '\n';
		scores_.addPoint(winner->getName());
	}
	else
	{
		scores_.addPoint(p1.getName());
		scores_.addPoint(p2.getName());
		std::cout << "Draw\n";
	}
	scores_.displayBoard();

	card1->flip();
	card2->flip();
	fluxDeck_.collect(std::move(card1));
	fluxDeck_.collect(std::move(card2));
	fluxDeck_.deal(p1);
	fluxDeck_.deal(p2);
}

std::unique_ptr<Card> Game::chooseCard(Player& player, int rNo, std::istream& in, std::ostream& out)
{
	//TODO: add logic 
	if (player.isPC())
	{
		player.flipCards();
		out << player.getName() << '\n' << player << '\n';
		player.flipCards();

		constexpr int low = static_cast<int>(Flux_value::A);
		constexpr int high = static_cast<int>(Flux_value::E);

		const int change = (rNo % 2 == 1) ? -1 : 1;
		std::size_t bestIndex = 0;
		int bestScore = low - 1;
		int bestCharge = (rNo % 2 == 1) ? 0 : 1;
		for (std::size_t i = 0; i < player.size(); i++)
		{
			const int score = static_cast<int>(player.at(i).getValue()) + change;
			const int chrg = static_cast<int>(player.at(i).getCharge());
			//avoid the lowest on odd / the highest on even rounds,
			//if cards value is better than previous card's value - swap.
			if (score >= low && score <= high && (score > bestScore || (score == bestScore && chrg == bestCharge)))
			{
				bestScore = score;
				bestIndex = i;
			}
		}
		return player.takeCard(bestIndex);
	}
	player.flipCards();
	out << player.getName() << "\n" << player;
	player.flipCards();

	int move = 0;
	while (true)
	{
		out << "\nSelect card to play(1-" << player.size() << "): ";
		//clang.tidy: comparison unsigned == signed.
		if (in >> move && move >= 1 && std::cmp_less_equal(move, player.size()))
		{
			return player.takeCard(move - 1);
		}
		if (in.eof())
		{
			std::cerr << "Input ended unexpectedly.\n";
			std::exit(EXIT_FAILURE);
		}
		in.clear();
		in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
	}
}

/**
 * Stage 2 helper.Uses modular arithmetic to find distance between suits
 * Returns 0 - Cards have the same suit.
 * Returns 1 || 2 - Card1 narrow || decisive win.
 * Return -1 || -2 - Card2 narrow || decisive win.
 * @param card1 - Card constant reference
 * @param card2 - Card constant reference
 * @return int - distance between items.
 */
int Game::get_distance(const Card& card1, const Card& card2)
{
	static constexpr int result[] = {0,1,2,-2,-1}; // one array through compile time.
	const int distance = (static_cast<int>(card2.getSuit()) - static_cast<int>(card1.getSuit()) + 5) % 5;	
	return result[distance];
}

Player* Game::resolveRound(const Card& card1, const Card& card2, Player& p1, Player& p2, int roundNo)
{
	constexpr int low = static_cast<int>(Flux_value::A);
	constexpr int high = static_cast<int>(Flux_value::E);
	//Stage 1
	const int change = (roundNo % 2 == 1) ? -1 : 1;
	int p1_score = static_cast<int>(card1.getValue()) + change;
	int p2_score = static_cast<int>(card2.getValue()) + change;

	const bool out1 = p1_score < low || p1_score > high;
	const bool out2 = p2_score < low || p2_score > high;
	//TODO: add messages on early round exit.
	if (out1 && out2) return nullptr;
	if (out1) return &p2;
	if (out2) return &p1;
	
	std::cout << p1.getName() << " card value: " << static_cast<char>('A' + p1_score - low) << '\n'
		<< p2.getName() << " card value: " << static_cast<char>('A' + p2_score - low) << '\n';
	std::cout << "Values of both cards changed by (" << change << ")\n\n\tStage 2 - Suits comparison\n";
	//Stage 2
	int bonus = get_distance(card1, card2);
	if (bonus > 0)
	{
		p1_score += bonus;
		std::cout << p1.getName() << " gains advantage by " << bonus << "!\n";
	}
	else if (bonus < 0)
	{
		p2_score -= bonus;
		std::cout << p2.getName() << " gains advantage by " << -bonus << "!\n";
	}
	else
	{
		std::cout << "Same suit, no advantage.\n";
	}

	std::cout << p1.getName() << " card value: " << static_cast<char>('A' + p1_score - low) << '\n'
			  << p2.getName() << " card value: " << static_cast<char>('A' + p2_score - low) << '\n';
	std::cout << "\n\n\tStage 3 - Let's compare values again!\n";
	if (p1_score == p2_score)
	{
		const int chrg_card_1 = static_cast<int>(card1.getCharge());
		const int chrg_card_2 = static_cast<int>(card2.getCharge());
		std::cout << "Both values are equal! Let's compare charges...\n";

		if (chrg_card_1 == chrg_card_2)
		{
			std::cout << "\n\tDRAW! Both have cards have equal charge.\n";
			return nullptr;
		}
		if (change < 0)
		{
			if (chrg_card_1 < chrg_card_2)
			{
				std::cout << "\n\t" << p1.getName() << " wins!";
				return &p1;
			}
			std::cout << "\n\t" << p2.getName() << " wins!";
			return &p2;
		}
		if (chrg_card_1 > chrg_card_2)
		{
			std::cout << "\n\t" << p1.getName() << " wins!";
			return &p1;
		}
		std::cout << "\n\t" << p2.getName() << " wins!";
		return &p2;
	}
	return p1_score > p2_score ? &p1 : &p2;
}

void Game::play()
{
	Player& player1 = *players_.at(0);
	Player& player2 = *players_.at(1);
	for (int i=0; i<5; i++)
	{
		fluxDeck_.deal(player1);
		fluxDeck_.deal(player2);
	}
	int round_count = 1;
	//TODO: add early escape from a game.  
	while (round_count <= 15)
	{
		std::cout << "\n\tRound no." << round_count << "\n\n";
		playRound(round_count++, player1, player2);
		if (scores_.hasWon(player1.getName()))
		{
			std::cout << player1.getName() << " wins the game!\n";
			return;
		}
		if (scores_.hasWon(player2.getName()))
		{
			std::cout << player2.getName() << " wins the game!\n";
			return;
		}
	}
	std::cout << "That was last round. Thank you for a game!\n";

}
