/*
 * @file AI.h
 * @brief Declares the class that computes AI player movement using A*.
 * @author Roel Kuipers
 */

#ifndef AI_H_
#define AI_H_

#include <functional>
#include "Game.h"

/*
 * @brief AI algorithm that collects all treasures and finds the exit.
 * Re-plans every turn using A* with enemy-avoidance weights and falls back to an evasion move if there are no safe paths.
 */
class AI {
	private:
		// Computes the Manhattan distance between two positions.
		int getDistance(Position a, Position b);

		/*
		 * @brief Checks if a cell is unsafe or safe.
		 * @param avoidAdjacent If true, cells adjacent to an enemy also count as dangerous.
		 */
		bool isDangerCell(Game& game, Position pos, bool avoidAdjacent);

		// Selects the nearest remaining treasure ('T') or the exit ('X') when all treasures are collected.
		Position chooseTarget(Game& game, Position start);

		// Converts a step from one position to another into ('w', 'a', 's', 'd')
		char posToDirection(Position from, Position to);

		/*
		 * @brief Runs A* from start to target and returns the first step's direction.
		 * @param avoidAdjacent If true, penalizes cells adjacent to enemies.
		 * @return ('w', 'a', 's', 'd') or ('\0') if no valid path exists.
		 */
		char findNextStepAStar(Game &game, Position start, Position target, bool avoidAdjacent);

	public:
		/*
		 * @brief Decides the AI algorithm's move for the current turn.
		 * @return ('w', 'a', 's', 'd')
		 */
		char getNextMove(Game& game);
};

#endif /* AI_H_ */
