#include "Game.hpp"
#include <ncurses.h>
#include "player.hpp"


Game::Game(int nLines, int nCols, int startX, int startY) : _nLine(nLines), _nCols(nCols), _startX(startX), _startY(startY), _screen(NULL) {
	player = new Player(2, 2, 1, "=:@>");
	this->_allEntities.push_back(player);
};

Game::Game() : _screen(NULL) {
	player = new Player(10, 5, 1, "@");
	this->_allEntities.push_back(player);
}

void	Game::init() {
	if (!initscr())
		throw Game::InitFailedException();
	this->_screen = newwin(_nLine, _nCols, _startY, _startX);
	if (!this->_screen)
		throw Game::InitFailedException();
	if (cbreak() == ERR
		|| curs_set(FALSE) == ERR
		|| noecho() == ERR 
		|| nodelay(this->_screen, TRUE) == ERR
		|| refresh() == ERR
		|| wrefresh(this->_screen) == ERR)
		throw Game::InitFailedException();

}

Game::~Game() {
	nocbreak();
	echo();
	delwin(this->_screen);
	endwin();
	std::list<Entity*>::iterator lstIt;
	for (lstIt = this->_allEntities.begin(); lstIt != this->_allEntities.end(); lstIt++) {
		delete *lstIt;
	}
}

void	Game::launch() {
	for (int input = 0; input != 'q'; input = wgetch(this->_screen)) {
		this->player->setIntput(input);
		this->worldUpdate();
		this->worldRender();
		napms(20);
	}
}

void	Game::newEntity(Entity* element) { 
	this->_allEntities.push_back(element); 
}

void	Game::worldRender() {
	std::list<Entity*>::iterator	lit;

	werase(this->_screen);
	box(this->_screen, ACS_VLINE, ACS_HLINE); // Faut il checker l'erreur
	for (lit = this->_allEntities.begin(); lit != this->_allEntities.end(); lit++) {
		Entity* curr = *lit;
		curr->render(this->_screen);
	}
	wrefresh(this->_screen);
}

void	Game::worldUpdate() {
	Entity*	curr;
	std::list<Entity*>::iterator	lit;

	for (lit = this->_allEntities.begin(); lit != this->_allEntities.end(); lit++) {
		curr = *lit;
		curr->update(*this);
	}

}

WINDOW*	Game::getWin() const {
	return this->_screen;
}

const char* Game::InitFailedException::what() const throw() {
	return "Error during initialisation";
}

Player	*Game::getPlayer()
{
	return (player);
}
