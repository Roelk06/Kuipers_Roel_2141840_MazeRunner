/*
 * @file GameWindow.h
 * @brief Declares the GameWindow class that hosts the FLTK interface, HUD, and input/AI loop.
 * @author Roel Kuipers
 */

#ifndef GAMEWINDOW_H_
#define GAMEWINDOW_H_

#include <FL/Fl_Window.H>
#include "AI.h"
#include "Grid.h"

/*
 * @brief Main FLTK window managing the maze grid, status, and Human/AI controls.
 */
class GameWindow: public Fl_Window{
	private:
		Game& game;
		Grid *grid;
		AI ai;
		bool aiMode;
		Fl_Box *status;
		Fl_Box *message;
		Fl_Box *summary;

		// Refreshes the score, lives, treasure and the turn status message.
		void updateStatus();

	public:
		/*
		 * @brief Constructs the window, initializes all widgets, and starts the AI timer if enabled.
		 * @param game Reference to the Game instance.
		 * @param aiMode If true, runs autonomously using AI, else it accepts human input.
		 */
		GameWindow(Game& game, bool aiMode = false);

		/*
		 * @brief Processes FLTK window events, translating key presses into turns in human mode.
		 * @param event FLTK event identifier.
		 * @return 1 if the event was handled, or the base Fl_Window::handle() result otherwise.
		 */
		int handle(int event);

		// Displays the final summary and writes the run results to last_run.txt.
		void showSummary();

		// Static FLTK timer callback that forwards scheduled tickets to the GameWindow instance.
		static void aiTimerCallback(void* userdata);

		// Executes a single AI turn and schedules the next tick until the game ends.
		void stepAI();

};

#endif /* GAMEWINDOW_H_ */
