#pragma once
#include <memory>
#include <vector>

#include "Card.h"
#include "Hand.h"

namespace FluxTest
{
	class DeckTest;
}


class Deck
{
	//to call Deck private from the unit test.
	friend class FluxTest::DeckTest;
public:
	/**
	 * @brief Reserves memory for a new deck (cards) and discarded pile (played),
	 * then creates new deck and shuffle content of fresh deck.
	 */
	Deck();
	/**
	* @brief Shuffle cards.
	*/
	void shuffleCards();
	/**
	* @brief Creates a Deck of 50 cards from Flux_suit, Flux_value, Flux_charge enum classes (Card.h).
	*/
	void createDeck();
	/**
	 * @brief Deal one card at a time and pop from the cards vector.
	 * @param aHand card receiver
	 */
	void deal(Hand& aHand);
	/**
	* @brief Refill empty played
	*/
	void refill();
	void collect(std::unique_ptr<Card> pCard);
	/**
	* @brief Test method - to verify size of cards vector and shuffle method.
	* @param flip Optional cards flip to see their face.
	*/
	void printDeck(bool flip=true);

private:
	std::vector<std::unique_ptr<Card>> cards; //Deck of card.
	std::vector<std::unique_ptr<Card>> played;// cards used in a game collected through collect method
};

