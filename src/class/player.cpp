#include <ncurses.h>
#include "player.hpp"
#include "entity.hpp"
#include "Game.hpp"

Player::Player(int x, int y, int nb_lives, string display) : Entity(x, y, nb_lives, display) {
	this->input = 0;
}

void	Player::render(WINDOW *screen)
{
	mvwprintw(screen, y, x, "%s", display.c_str());
}

void	Player::shoot(Game& game) {
	BasicProjectile*	bullet;

	bullet = new BasicProjectile(this->x + 1, this->y, RIGHT);
	game.newEntity(bullet, game.getBullets());
}

void	Player::update(Game& game) {
	if (this->handle_input()) {
		this->shoot(game);	
	}
};

void	Player::setIntput(int c) {
	this->input = c;
}

int	Player::handle_input()
{
	if (this->input == 'w')
		y--;
	else if (this->input == 's')
		y++;
	else if (this->input == 'd')
		x++;
	else if (this->input == 'a')
		x--;
	else if (this->input == ' ')
		return 1;
	return 0;
};
