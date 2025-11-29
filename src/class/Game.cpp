#include "Game.hpp"
#include <ncurses.h>
#include "player.hpp"
#include "Enemy.hpp"
#include <sys/time.h>

int    delta_time(struct timeval *time, int threshold)
{
    int                delta;
    struct timeval    new_time;

    if (gettimeofday(&new_time, NULL) == -1)
        exit(1);
    if (time->tv_usec < new_time.tv_usec)
        delta = new_time.tv_usec - time->tv_usec;
    else
        delta = 1000000 + new_time.tv_usec - time->tv_usec;
    if (delta >= threshold)
    {
        time->tv_usec = new_time.tv_usec;
        return (1);
    }
    return (0);
}

Game::Game(int nLines, int nCols, int startX, int startY) : _nLine(nLines), _nCols(nCols), _startX(startX), _startY(startY), _screen(NULL) {
	player = new Player(2, 2, 1, "@");
	this->_entities.push_back(player);
};

Game::Game() : _screen(NULL) {
	player = new Player(10, 5, 1, "@");
	this->_entities.push_back(player);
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
	std::vector<Entity*>::iterator it;
	for (it = this->_entities.begin(); it != this->_entities.end(); it++) {
		delete *it;
	}
	for (it = this->_bullet.begin(); it != this->_bullet.end(); it++) {
		delete *it;
	}
}

void	Game::launch() {
	struct timeval	time;
	gettimeofday(&time, NULL);
	this->newEntity(new BasicEnemy(95, 20, 1, "Y"), this->getEntities());
	for (int input = 0; input != 'q' ; input = wgetch(this->_screen)) {
		if (!delta_time(&time, 16676))
			continue ;
		this->player->setIntput(input);
		this->worldUpdate();
		this->worldRender();
		napms(20);
	}
}

void	Game::newEntity(Entity* element, std::vector<Entity*> *cat) {
	cat->push_back(element);
}

std::vector<Entity*>	*Game::getBullets() {
	return &(this->_bullet);
}

std::vector<Entity*>	*Game::getEntities() {
	return &(this->_entities);
}

void	Game::worldRender() {
	werase(this->_screen);
	box(this->_screen, ACS_VLINE, ACS_HLINE); // Faut il checker l'erreur
	std::vector<Entity*>::iterator it; 
	for (it = this->_entities.begin(); it != this->_entities.end(); it++) {
		Entity* curr = *it;
		curr->render(this->_screen);
	}
	for (it = this->_bullet.begin(); it != this->_bullet.end(); it++) {
		Entity* curr = *it;
		curr->render(this->_screen);
	}
	wrefresh(this->_screen);
}

void	Game::worldUpdate() {
	std::vector<Entity*>::iterator it;
	Entity*	curr;

	for (it = this->_entities.begin(); it != this->_entities.end(); it++) {
		if (it == this->_entities.end() || !*it)
			break;
		curr = *it;
		curr->update(*this);
	}
	for (it = this->_bullet.begin(); it != this->_bullet.end(); it++) {
		curr = *it;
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
