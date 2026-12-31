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
	ScoreBoard(int winning_score = 5);
	bool register_player(const std::string& name) { return board_.insert({ name, 0 }).second; }
	void add_point(const std::string& name);
	bool has_won(const std::string& name) const;
	void display_board() const;

private:
	int winning_score_;
	std::map<std::string, int> board_;

};

