#include <ncurses.h>
#include <iostream>
#include <sstream>
#include <string>
#include "Game.hpp"

int	getInput() {
	return getch();
}

int main() {
	try {
		Game game(40, 100, 5, 10);
	}
	catch (std::exception &e) {
		std::cout << e.what();
		cbreak();
		echo();
		endwin();
		return 1;
	}
	int input;
	while (1) {
		input = getInput();
		if (input == 'a')
			break;
	}
}
