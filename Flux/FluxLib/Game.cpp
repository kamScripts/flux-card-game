#include "Game.h"
#include <array>
#include <iostream>

/**
 * Class constructor 
 */
Game::Game()
{
	register_players();
}

/**
 * Calls input characters input and returns as string
 * @return std::string token
 */
std::string Game::read_token()
{
	std::string input;
	if (!(std::cin >> input))
	{
		throw std::runtime_error("Input ended unexpectedly.");
	}
	return input;
}

/**
 * Safely lowers char, ensures matching types before conversion.
 * @param ch: Character to lower
 * @return lowercase character
 */
char Game::my_to_lower(const char ch)
{
	return static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
}

/**
 * Prompts game type (PvP/PvE) and usernames.
 * @return Array of player names
 */
std::array<std::string, 2> Game::get_player_names()
{
	std::string user_input;


	while (user_input != "y" && user_input != "n" && user_input != "Y" && user_input != "N")
	{
		std::cout << "Would you like to play against Computer? (y/n): ";
		user_input = read_token();
		std::cout << '\n';
	}
	std::cout << "Player 1, please enter your name: ";
	const std::string p1 = read_token();
	std::string p2;
	switch (my_to_lower(user_input.at(0)))
	{
	case 'y':
		p2 = COMPUTER;
		break;
	case 'n':
		std::cout << "Player 1, please enter your name: ";
		p2 = read_token();
		while (p2 == p1)
		{
			std::cout << "Name in use. please select new name: ";
			p2 = read_token();
		}
		break;
	default:
		p2 = "Player 2";
		break;
	}
	return std::array{p1, p2};
}

/**
* Adds new players to the game loop and scoreboard.
*/
void Game::register_players()
{
	bool is_computer_playing = false;
	std::array<std::string, 2> players = get_player_names();

	for (auto& player : players)
	{
		scores_.register_player(player);
		is_computer_playing = player == COMPUTER;
		players_.push_back(std::make_unique<Player>(player, is_computer_playing));
	}
}

/**
* Plays a single round of Flux game and prepares 'table' for next round.
* @param round_no - round number.
* @param p1 - player 1.
* @param p2 - player 2.
* @throw std::logic_error
*/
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
			std::cout << "Draw! both scores are equal\n";
		}
		scores_.display_board();

		card1->flip();
		card2->flip();
		fluxDeck_.collect(std::move(card1));
		fluxDeck_.collect(std::move(card2));
		fluxDeck_.deal(p1);
		fluxDeck_.deal(p2);
	}
	catch (std::logic_error&)
	{
		throw;
	}
}

/**
* Selects Card with the highest value and winning charge for even and odd rounds.
* @param player - reference to Player instance.
* @param round_no - round number.
* @return unique pointer to selected Card
*/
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
		//if cards value is better than previous card's value - swap card index.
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

/**
 * Reads user input and returns card from player's hand.
 * @param player - reference to Player instance.
 * @param in - Input stream.
 * @return smart pointer to the Card instance.
 */
std::unique_ptr<Card> Game::read_card_no(Player& player, std::istream& in)
{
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
 * Handle computer and human moves, returning a card from player's hand
 * @param player - reference to Player instance.
 * @param round_no - round number.
 * @param in - Input stream.
 * @return smart pointer to the Card instance.
 */
std::unique_ptr<Card> Game::select_card(Player& player, const int round_no, std::istream& in)
{
	if (player.is_pc())
	{
		return computer_move(player, round_no);
	}
	player.flipCards();
	std::cout << player.get_name() << "\n" << player;
	player.flipCards();

	return read_card_no(player, in);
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
int Game::suit_bonus(const Card& card1, const Card& card2)
{
	static constexpr int result[] = {0, 1, 2, -2, -1}; // one array through compile time.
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
	if (int bonus = suit_bonus(card1, card2); bonus > 0)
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
	//Stage3
	if (p1_score == p2_score)
	{
		const int charge_1 = static_cast<int>(card1.getCharge());
		const int charge_2 = static_cast<int>(card2.getCharge());

		if (charge_1 == charge_2)
		{
			return nullptr;
		}
		if (change < 0) // Odd rounds
		{
			if (charge_1 < charge_2) //Player 1 wins
			{
				return &p1;
			}
			return &p2; //Player 2 wins
		}
		if (charge_1 > charge_2) // Even rounds
		{
			return &p1;
		}
		return &p2;
	}
	return p1_score > p2_score ? &p1 : &p2;
}

/**
 * Runs game of Flux until either players reach winning score or maximum.
 */
void Game::play()
{
	Player& player1 = *players_.at(0);
	Player& player2 = *players_.at(1);
	for (int i = 0; i < 5; i++)
	{
		fluxDeck_.deal(player1);
		fluxDeck_.deal(player2);
	}
	int round_count = 1;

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
