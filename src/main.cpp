#include <ncurses.h>
#include <iostream>
#include <sstream>
#include <string>
#include "Game.hpp"

int	getInput() {
	return getch();
}

int main() {
	Game game;
	try {
		game.init(40, 100, 5, 10);
	}
	catch (std::exception &e) {
		std::cout << e.what();
		return 1;
	}
	int input;
	while (1) {
		game.worldRender();
		input = getInput();
		if (input == 'a')
			break;
	}
	return 0;
}
