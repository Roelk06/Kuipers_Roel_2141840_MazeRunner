/*
 * @file Player.h
 * @brief Declares the Player class (which inherits from Character) with lives, score, and treasure tracking.
 * @author Roel Kuipers
 */

#ifndef PLAYER_H_
#define PLAYER_H_

#include "Character.h"

const int START_LIVES = 3;
const int TREASURE_POINTS = 10;

/*
 * @brief Represents the player character, tracking remaining lives, score, and collected treasure.
 */
class Player: public Character{
	private:
		int lives;
		int score;
		int treasure_collected;

	public:
		// Initializes the player with starting lives, zero score, and zero treasure.
		Player();

		// Returns the number of lives remaining.
		int getLives() const;

		// Returns the player's current score.
		int getScore() const;

		// Returns the amount of treasure collected so far.
		int getTreasuresCollected() const;

		// Decreases a player's remaining lives after an enemy collision.
		void loseLife();

		// Increases the treasure count and adds TREASURE_POINTS to the score.
		void collectTreasure();
};


#endif /* PLAYER_H_ */
