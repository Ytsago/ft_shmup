#include <ncurses.h>
#include "player.hpp"
#include "entity.hpp"

Player::Player(int x, int y, int nb_lives, string display) : Entity(x, y, nb_lives, display) {}


void	Player::render()
{
	mvprintw(y, x, "%s", display.c_str());
}

void	Player::move() {};

