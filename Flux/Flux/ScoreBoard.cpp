#include "ScoreBoard.h"

#include <iostream>

ScoreBoard::ScoreBoard(const int& maxScoreIn) : maxScore_(maxScoreIn) {}

bool ScoreBoard::addPoint(const std::string& player)
{
	int currentScore = board_[player];
	board_[player] = ++currentScore;
	if (currentScore > maxScore_)
	{
		return true;
	}
	return false;
}

void ScoreBoard::displayBoard() const
{
	for (auto iter = board_.cbegin();iter != board_.cend(); ++iter)
	{
		std::cout << iter->first << " : " << iter->second << '\n';
	}
}

