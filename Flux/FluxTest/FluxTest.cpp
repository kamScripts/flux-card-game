#include "pch.h"
#include "CppUnitTest.h"
#include "Game.h"
#include <set>
#include <tuple>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace FluxTest
{
	
	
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
		
	}
	
}
