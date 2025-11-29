#include "Game.hpp"
#include <ncurses.h>

Game::Game(int nLines, int nCols, int startX, int startY) {
	initscr();
	cbreak();
	curs_set(FALSE);
	noecho();
	this->_screen = NULL;//ewwin(nLines, nCols, startY, startX);
	if (!this->_screen)
		throw Game::InitFailedException();
	nodelay(this->_screen, TRUE);
}

Game::~Game() {
	nocbreak();
	echo();
	endwin();
}

const char* Game::InitFailedException::what() const throw() {
	return "Error during initialisation";
}
