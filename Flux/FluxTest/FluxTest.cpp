#include "pch.h"
#include "CppUnitTest.h"
#include "Game.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace FluxTest
{
	
	
	TEST_CLASS(FluxTest)
	{
		std::unique_ptr<Deck> deck;
		std::unique_ptr<Hand> hand;
	public:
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
			Assert::AreEqual(50, deck->cards_size(), L"Size should equal 50");
		}
	};
}
