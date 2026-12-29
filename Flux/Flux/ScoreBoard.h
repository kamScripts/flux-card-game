#pragma once
#include <string>
#include <map>

class ScoreBoard

{
public:
	ScoreBoard(const int& maxScoreIn = 4);
	void registerPlayer(const std::string& name) { board_.insert({ name, 0 }); }
	bool addPoint(const std::string& player);
	void displayBoard() const;

private:
	int maxScore_;
	std::map<std::string, int> board_;

};

