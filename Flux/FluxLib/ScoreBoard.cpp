#include "ScoreBoard.h"

#include <iostream>

ScoreBoard::ScoreBoard(int winningScore) : winningScore_(winningScore) {}

void ScoreBoard::addPoint(const std::string& name)
{
	try
	{
		int& score = ++board_.at(name);
		if (score > winningScore_)
		{
			throw std::logic_error("Player has already reached the winning score.");
		}
	} catch (std::out_of_range& e)
	{
		std::cerr << "Player not found\n" << e.what();
	}
}

bool ScoreBoard::hasWon(const std::string& name) const
{
	return board_.at(name) >= winningScore_;
}

void ScoreBoard::displayBoard() const
{
	for (auto iter = board_.cbegin();iter != board_.cend(); ++iter)
	{
		std::cout << iter->first << " : " << iter->second << '\n';
	}
}

