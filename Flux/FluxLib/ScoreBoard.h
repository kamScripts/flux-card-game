#pragma once
#include <string>
#include <map>

namespace FluxTest
{
	class ScoreboardTest;
}

class ScoreBoard
{
	friend class FluxTest::ScoreboardTest;
public:
	ScoreBoard(int winningScore = 5);
	bool registerPlayer(const std::string& name) { return board_.insert({ name, 0 }).second; }
	void addPoint(const std::string& name);
	bool hasWon(const std::string& name) const;
	void displayBoard() const;

private:
	int winningScore_;
	std::map<std::string, int> board_;

};

