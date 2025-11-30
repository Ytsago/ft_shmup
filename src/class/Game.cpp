#include "Game.hpp"
#include <ncurses.h>
#include "player.hpp"
#include "Enemy.hpp"
#include <sys/time.h>
#include <csignal>
#include <cmath>

extern sig_atomic_t g_sig;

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
	player = new Player(2, 2, 3, "=:@>");
	this->_allEntities.push_back(player);
};

Game::Game() : _screen(NULL) {
	player = new Player(10, 5, 1, "@");
	this->_allEntities.push_back(player);
}

void	Game::init() {
	if (!initscr())
		throw Game::InitFailedException();
	this->_screen = newwin( _nLine, _nCols, 0, 0);
	if (!this->_screen)
		throw Game::InitFailedException();
	if (cbreak() == ERR
		|| curs_set(FALSE) == ERR
		|| noecho() == ERR 
		|| nodelay(this->_screen, TRUE) == ERR
		|| refresh() == ERR
		|| wrefresh(this->_screen) == ERR
		|| keypad(this->_screen, true))
		throw Game::InitFailedException();
	this->_score = 0;
	this->_frame = 0;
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
	struct timeval	time, start, now;
	gettimeofday(&time, NULL);
	gettimeofday(&start, NULL);
	this->newEntity(new BasicEnemy(95, 20, 1, "Y"));
	for (int input = 0; input != 'q' && this->player->getHP() ; input = wgetch(this->_screen)) {
		if (!delta_time(&time, 16676)) {
			usleep(1000000/60);
			continue ;
		}
		/*if (g_sig == SIGWINCH) {
			endwin();
			clear();
			wrefresh(this->_screen);
			g_sig = -1;
		}
		if (COLS < this->_nCols || LINES <= this->_nLine) {
			mvwprintw(this->_screen, LINES / 2, COLS / 2 - 13 / 2, "Win to small");
			wrefresh(this->_screen);
			continue;
		}*/
		gettimeofday(&now, NULL);
		this->_elapsed_time = now.tv_sec - start.tv_sec;
		if (this->_frame % this->computeDif() == 0)
		{
			this->newEntity(new BasicEnemy(this->_nCols - 2, 1 + rand() % (this->_nLine - 2), 1, "Y"));
		}
		this->player->setIntput(input);
		this->worldUpdate();
		this->worldRender();
		this->_frame++;
	}
}

void	Game::newEntity(Entity* element) { 
	this->_allEntities.push_back(element); 
}

void	Game::worldRender() {
	std::list<Entity*>::iterator	lit;

	werase(this->_screen);
	box(this->_screen, ACS_VLINE, ACS_HLINE); // Faut il checker l'erreur
	mvwprintw(this->_screen, 0, 5, " time : %02ld: %02ld - score : %u - HP : %d ",
		   _elapsed_time / 60, _elapsed_time % 60, this->_score, this->player->getHP());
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
	this->cleanDead();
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

int		Game::getNbCols()
{
	return (_nCols);
}

int		Game::getNbLines()
{
	return (_nLine);
}

void	Game::cleanDead()
{
	this->_allEntities.remove_if([](Entity *e){
		if (e->getHP() <= 0)
		{
			delete e;
			return (true);
		}
		return (false);
	});
}

std::list<Entity*>	Game::getEntities()
{
	return (this->_allEntities);
}

int Game::computeDif() {
    return 1 + (365.0 / (1.0 + std::exp(0.005 * (this->_elapsed_time - 300.0))));
}
