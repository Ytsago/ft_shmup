#include "Game.hpp"
#include <ncurses.h>
#include <sys/time.h>
#include <csignal>
#include <cmath>
#include "BasicEnemy.hpp"
#include "OmniEnemy.hpp"
#include <cstring>
#include "FastEnemy.hpp"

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
	player = new Player(2, 2, 3, ">");
	this->_friends.push_back(player);
	this->_difficulty = 0;
};

Game::Game() : _screen(NULL) {
	player = new Player(10, 5, 1, "@");
	this->_friends.push_back(player);
	this->_difficulty = 0;
}
void Game::resizeWindow() {
    endwin();
    resizeterm(0,0);
    clear();
    refresh();

    if (this->_screen) {
        delwin(this->_screen);
    }
    this->_screen = subwin(stdscr, this->_nLine, this->_nCols, (LINES - this->_nLine) / 2, (COLS - this->_nCols) / 2);
    if (!this->_screen)
    	return ;
    nodelay(this->_screen, TRUE);
    keypad(this->_screen, TRUE);
}
void	Game::init() {
	if (!initscr())
		throw Game::InitFailedException();
	this->_screen = subwin(stdscr, _nLine, _nCols, (LINES - _nLine) / 2, (COLS - _nCols) / 2 );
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
	start_color();
	init_pair(1, COLOR_MAGENTA, COLOR_BLACK);
	init_pair(2, COLOR_CYAN, COLOR_BLACK);
	init_pair(4, COLOR_WHITE, COLOR_BLACK);
	attron(COLOR_PAIR(2));
	clear();
	refresh();
	attroff(COLOR_PAIR(2));
}

Game::~Game() {
	nocbreak();
	echo();
	if (this->_screen)
		delwin(this->_screen);
	endwin();
	std::list<AEntity*>::iterator lstIt;
	for (lstIt = this->_foes.begin(); lstIt != this->_foes.end(); lstIt++) {
		delete *lstIt;
	}
	for (lstIt = this->_friends.begin(); lstIt != this->_friends.end(); lstIt++) {
		delete *lstIt;
	}
}

void	Game::launch() {
	struct timeval	time, start, now;
	gettimeofday(&time, NULL);
	gettimeofday(&start, NULL);
	for (int input = 0; input != 'q' && this->player->getHP() ; input = wgetch(this->_screen)) {
		if (!delta_time(&time, 16676)) {
			usleep(1000000/60);
			continue ;
		}
		if (g_sig == SIGWINCH) {
			this->resizeWindow();
			g_sig = -1;
		}
		if (LINES < this->_nLine + 2 || COLS < this->_nCols + 2) {
			mvprintw(LINES / 2, COLS / 2 - 8, "%s", "Window too small");
			refresh();
			continue;
		}

		gettimeofday(&now, NULL);
		this->_elapsed_time = now.tv_sec - start.tv_sec;
		if (this->_frame % this->computeDif() == 0)
			this->genNewEnemy();
		this->player->setIntput(input);
		this->worldUpdate();
		this->worldRender();
		this->_frame++;
		if (input == '=')
			this->_difficulty++;
		else if (input == '-')
			this->_difficulty--;
		input = 0;
	}
	werase(this->_screen);
	wrefresh(this->_screen);
	mvwprintw(this->_screen, 1, 1, "GAME OVER");
	mvwprintw(this->_screen, 2, 1, "Score : %d", this->_score);
	mvwprintw(this->_screen, 3, 1, "You survived %02ld: %02ld", this->_elapsed_time / 60, this->_elapsed_time % 60);
	mvwprintw(this->_screen, 4, 1, "Press 'q' to quit");
	for (int input = 0; input != 'q' ; input = wgetch(this->_screen)) {
	}
}

void	Game::newEntity(AEntity* element, e_type type) { 
	if (type == ENEMY)
		this->_foes.push_back(element);
	else
		this->_friends.push_back(element);
}

std::list<AEntity*>&	Game::getFriends() {
	return this->_friends;
}

std::list<AEntity*>&	Game::getFoes() {
	return this->_foes;
}

const char	PAT[] = ".           *                         *                              ";
const int	PAT_SIZE = std::strlen(PAT);

void	renderBackground(WINDOW* screen, int col, int row) {
	static int		offset = 0;
	static unsigned frame = 0;
	static unsigned	magic = 808354341;

	wattron(screen, COLOR_PAIR(1));
	frame++;
	for (int i = 1; i < col - 1; i++) {
		for (int j = 1; j < row - 1; j++) {
			mvwaddch(screen, j, i, PAT[((i + j * magic) + offset) % (PAT_SIZE)]);
		}
	}
	if (frame % 15 == 0)
			offset++;
	wattroff(screen, COLOR_PAIR(1));
}

void	Game::worldRender() {
	std::list<AEntity*>::iterator	lit;
	AEntity*	curr;

	werase(this->_screen);
	box(this->_screen, ACS_VLINE, ACS_HLINE);
	mvwprintw(this->_screen, 0, 5, " time : %02ld: %02ld - score : %i - HP : %d difficulty : %u ",
		   _elapsed_time / 60, _elapsed_time % 60, this->_score, this->player->getHP(), this->_difficulty);
	mvwprintw(this->_screen, this->_nLine - 1, 5, "%s", this->player->getWeaponName().c_str());
	renderBackground(this->_screen, this->_nCols, this->_nLine);
	wattron(this->_screen, COLOR_PAIR(4));
	for (lit = this->_friends.begin(); lit != this->_friends.end(); lit++) {
		curr = *lit;
		curr->render(this->_screen);
	}
	wattroff(this->_screen, COLOR_PAIR(4));
	wattron(this->_screen, COLOR_PAIR(2));
	for (lit = this->_foes.begin(); lit != this->_foes.end(); lit++) {
		curr = *lit;
		curr->render(this->_screen);
	}
	wattroff(this->_screen, COLOR_PAIR(2));
	wrefresh(this->_screen);
}

void	Game::worldUpdate() {
	AEntity*	curr;
	std::list<AEntity*>::iterator	lit;

	for (lit = this->_friends.begin(); lit != this->_friends.end(); lit++) {
		curr = *lit;
		curr->update(*this);
	}
	this->worldCollide();
	for (lit = this->_foes.begin(); lit != this->_foes.end(); lit++) {
		curr = *lit;
		curr->update(*this);
	}
	this->worldCollide();
	this->cleanDead();
}

void	Game::worldCollide() {
	AEntity*	curr;
	std::list<AEntity*>::iterator	lit;

	for (lit = this->_friends.begin(); lit != this->_friends.end(); lit++) {
		curr = *lit;
		curr->collide(*this);
	}
	for (lit = this->_foes.begin(); lit != this->_foes.end(); lit++) {
		curr = *lit;
		curr->collide(*this);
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
	this->_friends.remove_if([](AEntity *e){
		if (e->getHP() <= 0)
		{
			delete e;
			return (true);
		}
		return (false);
	});
	this->_foes.remove_if([](AEntity *e){
		if (e->getHP() <= 0)
		{
			delete e;
			return (true);
		}
		return (false);
	});
}

int Game::computeDif() {
    return 5 + (365.0 / (1.0 + std::exp(0.005 * (this->_elapsed_time * this->_difficulty - 300.0))));
}

void	Game::genNewEnemy()
{
	int	x, y, dif, tmp;

	y = 1 + rand() % (this->_nLine - 2);
	x = this->_nCols - 2;
	dif = this->computeDif();
	tmp = rand() % 100;
	if (dif >= 200)
	{
		if (tmp < 10)
			this->newEntity(new FastEnemy(x, y), ENEMY);
		else if (tmp < 30)
			this->newEntity(new OmniEnemy(x, y), ENEMY);
		else
			this->newEntity(new BasicEnemy(x, y), ENEMY);
	}
	else if (dif >= 100)
	{
		if (tmp < 15)
			this->newEntity(new FastEnemy(x, y), ENEMY);
		else if (tmp < 50)
			this->newEntity(new OmniEnemy(x, y), ENEMY);
		else
			this->newEntity(new BasicEnemy(x, y), ENEMY);
	}
	else
	{
		if (tmp < 30)
			this->newEntity(new FastEnemy(x, y), ENEMY);
		else if (tmp < 80)
			this->newEntity(new OmniEnemy(x, y), ENEMY);
		else
			this->newEntity(new BasicEnemy(x, y), ENEMY);
	}
}

void	Game::addToScore(int incr)
{
	this->_score += incr;
}
