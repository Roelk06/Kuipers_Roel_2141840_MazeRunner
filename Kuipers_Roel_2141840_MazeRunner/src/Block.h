/*
 * @file Block.h
 * @brief Declares a block widget, representing a cell in the FLTK maze.
 * @author Roel Kuipers
 */

#ifndef BLOCK_H_
#define BLOCK_H_

#include <FL/Fl_Box.H>

// Pixel width/height of a maze cell.
const int BLOCK_SIZE = 30;

/*
 * @brief A FLTK box that renders a maze cell based on it's symbol.
 */
class Block: public Fl_Box{
	private:
		char symbol;

	public:
		/*
		 * @brief Constructs a block at given coordinates with an initial symbol.
		 * @param x Horizontal pixel position in the window.
		 * @param y Vertical pixel position in the window.
		 * @param symbol Maze character ('#', 'P', 'T', 'E', 'X', or '.').
		 */
		Block(int x, int y, char symbol);

		// Updates a cell's color and label based on the new symbol.
		void setSymbol(char symbol);
};

#endif /* BLOCK_H_ */
