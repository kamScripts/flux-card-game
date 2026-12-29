#pragma once
#include <memory>
#include <vector>
#include <iosfwd>
#include "Card.h"

class Hand
{
	friend std::ostream& operator<<(std::ostream& os, const Hand& aHand);
	
public:
	/**
	 * Reserves  max size of empty cards vector.
	 */
	Hand() { cards.reserve(5); }

	virtual ~Hand() = default;
	/**
	 * @brief Add new card to the cards vector
	 * @param pCard std::unique_ptr<Card> new card
	 */
	void add(std::unique_ptr<Card> pCard) { cards.push_back(std::move(pCard)); }
	/**
	 * @brief Flip cards either face-up or face-down
	 */
	void flipCards();
	/**
	 * @brief clear collection of cards
	 */
	void clear() { cards.clear(); }
	/**
	 * @brief Play card by moving ownership from hand to the caller.
	 * @param index Index of card to play.
	 * @return smart pointer to selected card.
	 */
	std::unique_ptr<Card> takeCard(std::size_t index);

	std::size_t size() const { return cards.size(); }

	const Card& at(std::size_t index) const { return *cards.at(index); }
private:
	std::vector<std::unique_ptr<Card>> cards;
};

