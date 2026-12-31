#pragma once
#include <memory>
#include <string>

#include "Card.h"
#include "Hand.h"

class Player : public Hand
{
public:
	Player(const std::string& nameIn = "", bool pc = false);

	std::unique_ptr<Card> play(std::size_t index) { return takeCard(index); }

	const std::string& get_name() const { return name_; }

	bool is_pc() const { return is_pc_; }
	
private:
	std::string name_;
	bool is_pc_;
};

