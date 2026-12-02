/*
 * @file Game.h
 * @brief Declares the Game class managing game state, turn rules, collisions and enemy AI
 * @author Roel Kuipers
 */

#ifndef GAME_H_
#define GAME_H_

#include "Maze.h"
#include "Player.h"
#include "Enemy.h"

/*
 * @brief Central controller coordinating the maze, player, enemies, and win/loss rules.
 */
class Game{
	private:
		Maze maze;
		Player player;
		Enemy enemies[NUM_ENEMIES];
		string message;
		int turns;
		bool won;

		// Returns the cell one step from the player in either ('w', 'a', 's', 'd').
		Position nextPosition(char direction);

		// Validates and applies a player move, returns false if blocked or invalid.
		bool movePlayer(char direction);

		// Collects a treasure if the player is standing on one.
		void collectTreasure();

		// Checks whether an enemy is allowed to move on a given cell.
		bool canEnemyMoveTo(Position position);

		// Computes the Manhattan distance between two positions.
		int getDistance(Position a, Position b);

		/*
		 * @brief Runs A* from start to target and computes the first step.
		 * @param start Current position of the enemy.
		 * @param target Position of the player.
		 * @return Next adjacent Position toward goal, or start if no path exists.
		 */
		Position findNextStepAStar(Position start, Position target);

		/*
		 * @brief Moves a signle enemy one cell.
		 * @param enemy Reference to the enemy to move.
		 * @param isSmart If true, chases the player via A*.
		 */
		void moveEnemy(Enemy& enemy, bool isSmart);

		// Handles player-enemy collsision by removing a life and setting the player's position to start.
		void checkCollision();

		// Checks whether the player reached the exit with all treasures collected.
		void checkExit();

	public:
		// Initializes an empty game state with zero turns and won set to false.
		Game();

		// Loads a maze from a .txt file and places the player and enemies to their starting cells.
		void load(const string& filename);

		// Generates a new random maze and places ther player and enemies to their starting cells.
		void generate();

		/*
		 * @brief Executes a full game turn: player move, interactions, enemy moves and turn counter.
		 * @param direction Either ('w', 'a', 's', 'd').
		 * @return True if the player's move was valid and a turn elapsed, otherwise it returns false.
		 */
		bool playTurn(char direction);

		// Returns the the display symbol at (row, col), prioritizing 'P', then 'E' and finally the maze tile.
		char getSymbol(int row, int col) const;

		// Returns the underlying maze tile and ignores dynamic entities.
		char getMazeSymbol(int row, int col) const;

		// Returns ture if an enemy is currently occupying the given position.
		bool isEnemyAt(Position position) const;

		// Returns a reference to the player.
		Player& getPlayer();

		// Returns the status message produced during the most recent turn.
		string getMessage();

		// Returns the total number of valid turns.
		int getTurns();

		// Returns how many uncollected treasures are left in the maze.
		int getTreasuresLeft();

		// Returns true if the player has collected all treasures and reached the exit.
		bool hasWon();

		// Returns true if the game has ended (either won or no lives left).
		bool isOver();

		/*
		 * @brief Writes the final summary to any output stream.
		 * @param out Destination output stream.
		 * @param mode Label for the game mode ('Human', or 'AI').
		 */
		void writeSummary(ostream& out, string mode);
};

#endif /* GAME_H_ */
