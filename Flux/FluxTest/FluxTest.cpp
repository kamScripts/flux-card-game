#include "pch.h"
#include "CppUnitTest.h"
#include "Game.h"
#include <set>
#include <tuple>


using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace FluxTest
{
	static auto makeCard(Flux_suit suit, Flux_value value, Flux_charge charge)
	{
		return Card(suit, value, charge);
	}
	TEST_CLASS(DeckTest)
	{
		std::unique_ptr<Deck> deck;
		std::unique_ptr<Hand> hand;
	public:
		static std::set<std::tuple<int, int, int>> distinct_cards(const Deck& deck)
		{
			std::set<std::tuple<int, int, int>> unique_cards;
			for (auto& c : deck.cards)
			{
				unique_cards.emplace(
					static_cast<int>(c->getCharge()),
					static_cast<int>(c->getSuit()),
					static_cast<int>(c->getValue())
				);
			}
			return unique_cards;
		}
		static std::vector<const Card*> snapshot(const Deck& deck)
		{
			std::vector<const Card*> result;
			result.reserve(deck.cards.size());
			for (const auto& c: deck.cards)
			{
				result.push_back(c.get());
			}
			return result;
		}

		TEST_METHOD_INITIALIZE(SetUp)
		{
			deck = std::make_unique<Deck>();
			hand = std::make_unique<Hand>();
		}
		TEST_METHOD_CLEANUP(Teardown)
		{
			hand.reset();
			deck.reset();
		}
		TEST_METHOD(New_Deck_has_50_cards)
		{
			const int s = static_cast<int>(deck->cards.size());
			Assert::AreEqual(50, s, L"Size should equal 50");
		}
		TEST_METHOD(New_Deck_contains_unique_cards)
		{
			const auto unique_cards = distinct_cards(*deck);
			Assert::AreEqual(50, static_cast<int>(deck->cards.size()));
			Assert::AreEqual(50, static_cast<int>(unique_cards.size()));
		}
		TEST_METHOD(shuffle_deck_guarantee_reordered_vector)
		{
			const auto before = snapshot(*deck);
			deck->shuffleCards();
			Assert::IsTrue(before != snapshot(*deck));
		}
		TEST_METHOD(deals_moves_one_card)
		{
			deck->deal(*hand);
			Assert::AreEqual(49, static_cast<int>(deck->cards.size()));
			Assert::AreEqual(1, static_cast<int>(hand->size()));
		}
		TEST_METHOD(collect_played_cards_and_refill_deck)
		{
			deck->deal(*hand);
			deck->collect(hand->takeCard(0));			
			deck->refill();
			Assert::AreEqual(0, static_cast<int>(hand->size()));
			Assert::AreEqual(0, static_cast<int>(deck->played.size()));
			Assert::AreEqual(50, static_cast<int>(deck->cards.size()));
		}

	};
	TEST_CLASS(GameTest)
	{
		std::unique_ptr<Player> player1;
		std::unique_ptr<Player> player2;

	public:
		
		Player* resolve_round(Card card1, Card card2, int round_no) const
		{
			Player* winner = Game::resolve_round(
				card1,
				card2,
				*player1,
				*player2,
				round_no
			);
			return winner;
		}
		TEST_METHOD_INITIALIZE(SetUp)
		{
			player1 = std::make_unique<Player>("p1");
			player2 = std::make_unique<Player>("p2");

			
		}
		TEST_METHOD_CLEANUP(Teardown)
		{
			player1.reset();
			player2.reset();
		}
		TEST_METHOD(odd_round_A_cards_eliminated)
		{
			Player* winner = resolve_round(
			makeCard(Flux_suit::JUPITER, Flux_value::A, Flux_charge::NEGATIVE),
			makeCard(Flux_suit::JUPITER, Flux_value::B,Flux_charge::NEGATIVE),
			1
			);
			Assert::IsTrue(winner == player2.get());
		}

		TEST_METHOD(even_round_E_card_eliminated)
		{
			Player* winner = resolve_round(
				makeCard(Flux_suit::JUPITER, Flux_value::A, Flux_charge::NEGATIVE),
				makeCard(Flux_suit::JUPITER, Flux_value::E, Flux_charge::NEGATIVE),
				2
			);
			Assert::IsTrue(winner == player1.get());
		}
		TEST_METHOD(even_round_Tied_score_Positive_charge_wins)
		{
			Player* winner = resolve_round(
				makeCard(Flux_suit::JUPITER, Flux_value::C, Flux_charge::NEGATIVE),
				makeCard(Flux_suit::VENUS, Flux_value::A, Flux_charge::POSITIVE),
				2
			);
			Assert::IsTrue(winner == player2.get());
		}
		TEST_METHOD(suit_gives_decive_win)
		{
			Player* winner = resolve_round(
				makeCard(Flux_suit::MERCURY, Flux_value::A, Flux_charge::NEGATIVE),
				makeCard(Flux_suit::MARS, Flux_value::B, Flux_charge::POSITIVE),
				2
			);
			Assert::IsTrue(winner == player1.get());
		}
		TEST_METHOD(select_card_invalid_choice_then_valid)
		{
			player1->add(std::make_unique<Card>(makeCard(Flux_suit::MERCURY, Flux_value::A, Flux_charge::NEGATIVE)));
			std::istringstream in("aaa\n8\n1\n");
			const auto choice = Game::select_card((*player1), 1, in);

			Assert::IsTrue(choice != nullptr);
			Assert::AreEqual(0, static_cast<int>(player1->size()));
		}

	};
	TEST_CLASS(ScoreboardTest)
	{
		std::unique_ptr<Player> player1;
		std::unique_ptr<Player> player2;
		static auto makeScoreboard(int size)
		{
			return ScoreBoard(size);
		}
		public:
			TEST_METHOD_INITIALIZE(SetUp)
			{
				player1 = std::make_unique<Player>("p1");
				player2 = std::make_unique<Player>("p2");
			}
			TEST_METHOD_CLEANUP(Teardown)
			{
				player1.reset();
				player2.reset();
			}
			TEST_METHOD(scores_register_users)
			{
				ScoreBoard scores = makeScoreboard(1);
				scores.register_player(player1->get_name());

				Assert::AreEqual(0, scores.board_.at(player1->get_name()));
				Assert::ExpectException<std::out_of_range>([&] { return scores.board_.at(player2->get_name()); });
			}
			TEST_METHOD(hasWon_correctly_reports_winner)
			{
				ScoreBoard scores = makeScoreboard(1);
				scores.register_player(player1->get_name());		
				scores.add_point(player1->get_name());
				Assert::IsTrue(scores.has_won(player1->get_name()));
			}
			TEST_METHOD(scoreboard_throws_logic_error_after_exceed_winning_score)
			{
				ScoreBoard scores = makeScoreboard(1);
				scores.register_player(player1->get_name());
				scores.add_point(player1->get_name());
				
				Assert::ExpectException<std::logic_error>([&] { scores.add_point(player1->get_name()); });
			}		
	};
	TEST_CLASS(ComputerMovesTest)
	{
		std::unique_ptr<Player> pc_player_;



	public:
		TEST_METHOD_INITIALIZE(SetUp)
		{
			pc_player_ = std::make_unique<Player>("pc", true);
			
		}
		TEST_METHOD_CLEANUP(Teardown)
		{
			pc_player_.reset();
		}
		TEST_METHOD(computer_avoids_stage_1_elimination)
		{			
			pc_player_->add(std::make_unique<Card>(Flux_suit::MARS, Flux_value::A, Flux_charge::POSITIVE));
			pc_player_->add(std::make_unique<Card>(Flux_suit::MARS, Flux_value::C, Flux_charge::NEGATIVE));
			auto choice = Game::computer_move(*pc_player_, 2);
			Assert::IsTrue(choice->getValue() == Flux_value::C);

		}

		TEST_METHOD(computer_prefers_positive_on_even_round)
		{
			pc_player_->add(std::make_unique<Card>(Flux_suit::JUPITER, Flux_value::C, Flux_charge::NEGATIVE));
			pc_player_->add(std::make_unique<Card>(Flux_suit::MARS, Flux_value::C, Flux_charge::POSITIVE));
			auto choice = Game::computer_move(*pc_player_, 2);
			Assert::IsTrue(choice->getCharge() == Flux_charge::POSITIVE);
		}
	};
}
