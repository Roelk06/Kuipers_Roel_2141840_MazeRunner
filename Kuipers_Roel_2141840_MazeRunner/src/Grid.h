/*
 * @file Grid.h
 * @brief Declares the Grid widget managing the 2d array of FLTK Block cells.
 * @author Roel Kuipers
 */

#ifndef GRID_H_
#define GRID_H_

#include "Block.h"
#include "Game.h"

// Number of cells along one side of the square grid.
const int G_SIZE = 20;

// Total pixel width and height of the rendered maze.
const int GRID_SIZE = G_SIZE*BLOCK_SIZE;

/*
 * @brief FLTK container widget that builds and refreshes the 20x20 grid.
 */
class Grid : public Fl_Box{
	private:
		Block* blocks[SIZE][SIZE];

		// Allocates and positions all 20x20 Block widgets using the initial game state.
		void createGrid(const Game& game);

	public:
		/*
		 * @brief Constructs the Grid at the given screen coordinates and populates its blocks.
		 * @param x Horizontal pixel position of the grid's top-left corner.
		 * @param y Vertical pixel position of the grid's top-left corner.
		 * @param game Reference to the active Game instance providing cell symbols.
		 */
		Grid(int x, int y, const Game& game);

		// Synchronizes every Block's visual symbol with the current Game state after a turn.
		void update(const Game& game);
};

#endif /* GRID_H_ */
