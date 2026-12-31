#include "ScoreBoard.h"

#include <iostream>

ScoreBoard::ScoreBoard(const int winning_score) : winning_score_(winning_score) {}

void ScoreBoard::add_point(const std::string& name)
{
	try
	{
		if (const int& score = ++board_.at(name); score > winning_score_)
		{
			throw std::logic_error("Player has already reached the winning score.");
		}
	} catch (std::out_of_range& e)
	{
		std::cerr << "Player not found\n" << e.what();
	}
}

bool ScoreBoard::has_won(const std::string& name) const
{
	return board_.at(name) >= winning_score_;
}

void ScoreBoard::display_board() const
{
	for (auto iter = board_.cbegin();iter != board_.cend(); ++iter)
	{
		std::cout << iter->first << " : " << iter->second << '\n';
	}
}

