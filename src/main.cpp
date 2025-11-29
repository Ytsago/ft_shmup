#include <ncurses.h>
#include <iostream>
#include "Game.hpp"

#define NB_LINES 40
#define NB_COLS 100
#define START_X	5
#define START_Y 10

int main() {
	Game game(NB_LINES, NB_COLS, START_X + 2, START_Y + 2);
	try {
		game.init();
	}
	catch (std::exception &e) {
		std::cout << e.what();
		return 1;
	}
	game.launch();
	return 0;
}
