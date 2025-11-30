#include <ncurses.h>
#include <iostream>
#include "Game.hpp"
#include <cstdlib>
#include <csignal>

#define NB_LINES 20
#define NB_COLS 100
#define START_X	5
#define START_Y 10

sig_atomic_t g_sig = -1;

void	signalHandler(int sig) {
	g_sig = sig;
}

int main() {
	srand(time(0));
	Game game(NB_LINES, NB_COLS, START_X + 2, START_Y + 2);
	signal(SIGWINCH, signalHandler);
	try {
		game.init();
		game.launch();
	}
	catch (std::exception &e) {
		std::cout << e.what();
		return 1;
	}
	return 0;
}
