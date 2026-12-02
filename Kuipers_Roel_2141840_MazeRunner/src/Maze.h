/*
 * @file Maze.h
 * @brief Declares the Maze class responsible for loading, validating, generating, and querieng the 20x20 grid.
 * @author Roel Kuipers
 */

#ifndef MAZE_H_
#define MAZE_H_

#include <iostream>
#include <fstream>
#include <vector>
#include <random>
#include <queue>
#include <cstdlib>
#include <cmath>
#include "Position.h"
using namespace std;

const int SIZE = 20;
const int NUM_TREASURES = 5;
const int NUM_ENEMIES = 3;

/*
 * @brief Stores the static 20x20 maze layout, entity starting positions, and map query helpers.
 */
class Maze{
	private:
		char grid[SIZE][SIZE];
		Position playerStart;
		Position enemyStarts[NUM_ENEMIES];

		// Verifies that the loaded grid contains valid symbols and exact entity counts.
		void validate();

		/*
		 * @brief Flood-fills from start via BFS to collect all reachable open cells and seals of isolated pockets.
		 * @param start Starting open cell for the reachability search.
		 * @return List of all reachable positions.
		 */
		vector<Position> collectReachableCells(Position start);

		// Computes the Manhattan distance between two positions.
		int getDistance(Position a, Position b);

	public:
		// Initialises an empty Maze with playerStart at (0, 0).
		Maze();

		/*
		 * @brief Loads and validates a 20x20 maze from a text file.
		 * @param filename Path to the maze .txt file.
		 * @throws A string if the file cannot be opened, has wrong dimensions, or fails validation.
		 */
		void load(const string& filename);

		// Procedurally generates a solvable 20x20 maze with spaced exit, treasures, and enemies.
		void generate();

		// Returns the player's starting position.
		Position getPlayerStart() const;

		// Returns tha starting position of the enemy at the given index.
		Position getEnemyStart(int index);

		// Returns the static map character stored at (row, col).
		char getSymbol(int row, int col) const;

		// Returns true if the position given is within grid bounds.
		bool isInside(Position position);

		// Returns true if the given position is a wall ('#').
		bool isWall(Position position);

		// Returns true if the given position is a treasure ('T').
		bool isTreasure(Position position);

		// Replaces a collected treasure with an empty cell ('.').
		void removeTreasure(Position position);

		// Returns true if the given position is the exit ('X').
		bool isExit(Position position);

		// Counts how many uncollected treasures ('T') are left in the grid.
		int countTreasures();
};

#endif /* MAZE_H_ */

