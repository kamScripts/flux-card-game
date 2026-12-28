# Flux Game Pseudocode


- Propose singleplayer(PvE) or multiplayer(PvP);
- if user PvE
	- Ask for Human player name
	- Create first Computer Player
	- Create second Human Player
- Otherwise
	- Ask for both players name
	- Create both players 
- Deal 5 cards to both players
- Initialize ScoreBoard
- Decide who reveal first card in round 1 
- Start Game
	- While both scores are less than 4 points play round
		- play Stage 1
			- Both players reveal a card
			- If round number is odd
				- Reduce value of revealed card by 1
				- If value of card falls below A
					- Opponent wins
				- Else if both cards fall below
					-
