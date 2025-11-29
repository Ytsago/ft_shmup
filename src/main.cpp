#include <ncurses.h>
#include <iostream>
#include "Game.hpp"
#include <cstdlib>

#define NB_LINES 40
#define NB_COLS 100
#define START_X	5
#define START_Y 10

int main() {
	srand(time(0));
	Game game(NB_LINES, NB_COLS, START_X + 2, START_Y + 2);
	try {
		game.init();
	}
	catch (std::exception &e) {
		std::cout << e.what();
		return 1;
	}
	int input;
	Player	*player = game.getPlayer();
	game.worldRender();
	while ((input = getch()) != 'q') {
		player->handle_input(input, NB_LINES, NB_COLS);
		// game.worldUpdate();
		game.worldRender();
	}
	return 0;
}
