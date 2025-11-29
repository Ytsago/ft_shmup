#include <ncurses.h>
#include "player.hpp"
#include "entity.hpp"

Player::Player(int x, int y, int nb_lives, string display) : Entity(x, y, nb_lives, display) {}


void	Player::render(WINDOW *screen)
{
	mvwprintw(screen, y, x, "%s", display.c_str());
}

void	Player::move() {};

void	Player::handle_input(int c, int nbLines, int nbCols)
{
	if (c == 'w' && y > 1)
		y--;
	else if (c == 's' && y < nbLines - 2)
		y++;
	else if (c == 'd' && x < nbCols - 2)
		x++;
	else if (c == 'a' && x > 1)
		x--;
};

void	Player::update(Game &game) {};
