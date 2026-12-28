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
					- Opponent wins round, end round
				- Else if both cards fall below
					- draw, noone get points, end round
				- Otherwise
					- proceed to next stage
		- play Stage 2
			- Compare suits
			- If player's suit is higher by 1 than opponent
				- Increase a winning card's value by 1
			- Else if player's suit is higher by 2 than opponent
				- Increase winning card's value by 2.
			- Otherwise
				- Proceed to next round
		- play Stage 3
			- Compare both cards value
				- If player's card is higher player wins round
				- Else if both cards are even
					- Compare cards charge
						- If both charge is equal
							- Declare draw 
						- If round is odd
							-  Negative charge beats Positive
						- Otherwise
							- Positive charge beats Negative
	- Anounce winner and ask if player want to play again.  





