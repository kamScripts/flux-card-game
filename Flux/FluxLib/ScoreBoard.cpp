#include "ScoreBoard.h"

#include <iostream>

ScoreBoard::ScoreBoard(int winningScore) : winningScore_(winningScore) {}

void ScoreBoard::addPoint(const std::string& name)
{
	++board_.at(name);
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

