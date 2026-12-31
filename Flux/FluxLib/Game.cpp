#include "Game.h"

#include <iostream>
#include <utility>

Game::Game()
{
 	register_players();
}

std::string Game::read_token()
{
	std::string input;
	if (!(std::cin >> input))
	{
		throw std::runtime_error("Input ended unexpectedly.");
	}
	return input;
}

void Game::register_players()
{
	bool is_computer_playing = true;
	std::string name1;
	std::string name2;

	std::string user_input;

	while (user_input != "y" && user_input != "n" && user_input != "Y" && user_input != "N")
	{
		std::cout << "Would you like to play against Computer? (y/n): ";
		user_input = read_token();
		std::cout << '\n';
	}
	
	if (user_input == "y" || user_input == "Y")
	{
		name1 = "Computer";
		scores_.register_player((name1));
	} else
	{
		is_computer_playing = false;
		std::cout << "Enter player name: ";
		name1 = read_token();
		while (!scores_.register_player(name1))
		{
			std::cout << "Name in use. please select new name: ";
			name1 = read_token();
			
		}
		std::cout << "\n\tWelcome " << name1 << "!\n";
	}
	std::cout << "Enter player name: ";
	name2 = read_token();
	while (!scores_.register_player(name2))
	{
		std::cout << "Name in use. please select new name: ";
		name2 = read_token();
	}
	std::cout << "\n\tWelcome " << name2 << "!\n";

	players_.emplace_back(std::make_unique<Player>(name1, is_computer_playing));
	players_.emplace_back(std::make_unique<Player>(name2));
}

void Game::play_round(const int round_no, Player& p1, Player& p2)
{

	auto card1 = select_card(p1, round_no);
	auto card2 = select_card(p2, round_no);
	card1->flip();
	card2->flip();
	std::cout << '\t' << p1.get_name() << ": " << *card1 << '\n' << std::string(20, ' ') << "VS\n";
	std::cout << '\t' << p2.get_name() << ": " << *card2 << '\n';
	try
	{

		if (const Player* winner = resolve_round(*card1, *card2, p1, p2, round_no))
		{
			std::cout << winner->get_name() << " wins round " << round_no << '\n';
			scores_.add_point(winner->get_name());
		}
		else
		{
			scores_.add_point(p1.get_name());
			scores_.add_point(p2.get_name());
			std::cout << "Draw\n";
		}
		scores_.display_board();

		card1->flip();
		card2->flip();
		fluxDeck_.collect(std::move(card1));
		fluxDeck_.collect(std::move(card2));
		fluxDeck_.deal(p1);
		fluxDeck_.deal(p2);
	} catch (std::logic_error&)
	{
		throw;
	}
}

std::unique_ptr<Card> Game::computer_move(Player& player, const int round_no)
{
	constexpr int low = static_cast<int>(Flux_value::A);
	constexpr int high = static_cast<int>(Flux_value::E);

	const int change = (round_no % 2 == 1) ? -1 : 1;
	std::size_t best_index = 0;
	int best_score = low - 1;
	const int best_charge = (round_no % 2 == 1) ? 0 : 1;
	for (std::size_t i = 0; i < player.size(); i++)
	{
		const int score = static_cast<int>(player.at(i).getValue()) + change;
		//avoid the lowest on odd / the highest on even rounds,
		//if cards value is better than previous card's value - swap.
		if (
			const int charge = static_cast<int>(player.at(i).getCharge());
			score >= low && score <= high && 
			(score > best_score || (score == best_score && charge == best_charge)))
		{
			best_score = score;
			best_index = i;
		}
	}
	return player.takeCard(best_index);
}

std::unique_ptr<Card> Game::select_card(Player& player, const int round_no, std::istream& in)
{
	if (player.is_pc())
	{
		return computer_move(player, round_no);
	}
	player.flipCards();
	std::cout << player.get_name() << "\n" << player;
	player.flipCards();

	int move = 0;
	while (true)
	{
		std::cout << "\nSelect card to play(1-" << player.size() << "): ";
		//clang.tidy: comparison unsigned == signed.
		if (in >> move && move >= 1 && std::cmp_less_equal(move, player.size()))
		{
			return player.takeCard(move - 1);
		}
		if (in.eof())
		{
			throw std::runtime_error("Input ended unexpectedly.\n");
			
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

Player* Game::resolve_round(const Card& card1, const Card& card2, Player& p1, Player& p2, const int round_no)
{
	constexpr int low = static_cast<int>(Flux_value::A);
	constexpr int high = static_cast<int>(Flux_value::E);
	//Stage 1
	const int change = (round_no % 2 == 1) ? -1 : 1;
	int p1_score = static_cast<int>(card1.getValue()) + change;
	int p2_score = static_cast<int>(card2.getValue()) + change;

	const bool out1 = p1_score < low || p1_score > high;
	const bool out2 = p2_score < low || p2_score > high;
	//TODO: add messages on early round exit.
	if (out1 && out2) return nullptr;
	if (out1) return &p2;
	if (out2) return &p1;
	
	std::cout << p1.get_name() << " card value: " << static_cast<char>('A' + p1_score - low) << '\n'
		<< p2.get_name() << " card value: " << static_cast<char>('A' + p2_score - low) << '\n';
	std::cout << "Values of both cards changed by (" << change << ")\n\n\tStage 2 - Suits comparison\n";
	//Stage 2
	int bonus = get_distance(card1, card2);
	if (bonus > 0)
	{
		p1_score += bonus;
		std::cout << p1.get_name() << " gains advantage by " << bonus << "!\n";
	}
	else if (bonus < 0)
	{
		p2_score -= bonus;
		std::cout << p2.get_name() << " gains advantage by " << -bonus << "!\n";
	}
	else
	{
		std::cout << "Same suit, no advantage.\n";
	}

	std::cout << p1.get_name() << " card value: " << static_cast<char>('A' + p1_score - low) << '\n'
			  << p2.get_name() << " card value: " << static_cast<char>('A' + p2_score - low) << '\n';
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
				std::cout << "\n\t" << p1.get_name() << " wins!";
				return &p1;
			}
			std::cout << "\n\t" << p2.get_name() << " wins!";
			return &p2;
		}
		if (chrg_card_1 > chrg_card_2)
		{
			std::cout << "\n\t" << p1.get_name() << " wins!";
			return &p1;
		}
		std::cout << "\n\t" << p2.get_name() << " wins!";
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

		play_round(round_count++, player1, player2);
		if (scores_.has_won(player1.get_name()))
		{
			std::cout << player1.get_name() << " wins the game!\n";
			return;
		}
		if (scores_.has_won(player2.get_name()))
		{
			std::cout << player2.get_name() << " wins the game!\n";
			return;
		}
	}
	std::cout << "That was last round. Thank you for a game!\n";

}
