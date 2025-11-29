#include "Game.hpp"
#include <ncurses.h>
#include "player.hpp"


Game::Game(int nLines, int nCols, int startX, int startY) : _nLine(nLines), _nCols(nCols), _startX(startX), _startY(startY), _screen(NULL) {
	Player* p1 = new Player(10, 5, 1, "@");
	this->_entities.push_back(p1);
};

Game::Game() : _screen(NULL) {
	Player* p1 = new Player(10, 5, 1, "@");
	this->_entities.push_back(p1);
}

void	Game::init(int nLines, int nCols, int startX, int startY) {
	if (!initscr())
		throw Game::InitFailedException();
	this->_screen = newwin(nLines, nCols, startY, startX);
	if (!this->_screen)
		throw Game::InitFailedException();
	if (cbreak() == ERR
		|| curs_set(FALSE) == ERR
		|| noecho() == ERR 
		|| nodelay(this->_screen, TRUE) == ERR
		|| box(this->_screen, ACS_VLINE, ACS_HLINE) == ERR
		|| refresh() == ERR
		|| wrefresh(this->_screen) == ERR)
		throw Game::InitFailedException();
}

Game::~Game() {
	nocbreak();
	echo();
	endwin();
}

void	Game::worldRender() {
	std::vector<Entity*>::iterator it; 
	for (it = this->_entities.begin(); it != this->_entities.end(); it++) {
		Entity* curr = *it;
		curr->render();
	}
	wrefresh(this->_screen);
}

WINDOW*	Game::getWin() const {
	return this->_screen;
}

const char* Game::InitFailedException::what() const throw() {
	return "Error during initialisation";
}
