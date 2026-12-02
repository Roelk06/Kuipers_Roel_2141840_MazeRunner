/*
 * @file Character.h
 * @brief Declares the Character base class shared by Player and Enemy.
 * @author Roel Kuipers
 */

#ifndef CHARACTER_H_
#define CHARACTER_H_

#include "Position.h"

/*
 * @brief Base class for mobile maze entities.
 */
class Character{
	private:
		Position position;

	public:
		// Initializes the character at (0, 0).
		Character();

		// Returns the character's current postition.
		Position getPosition() const;

		// Moves the character to a new position.
		void setPosition(Position newposition);

		// Returns true if the character is currently standing on that cell.
		bool isAt(Position cell);
};

#endif /* CHARACTER_H_ */
