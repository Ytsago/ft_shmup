#include <ncurses.h>
#include "player.hpp"

void	Player::render()
{
	mvprintw(y, x, "%s", display.c_str());
}
