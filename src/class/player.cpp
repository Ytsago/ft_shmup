#include <ncurses.h>
#include "player.hpp"
#include "entity.hpp"
#include "Game.hpp"
#include "Projectile.hpp"

Player::Player(int x, int y, int nb_lives, string display) : Entity(x, y, nb_lives, display) {
	this->input = 0;
	this->id = PLAYER;	
}

void	Player::render(WINDOW *screen)
{
	mvwprintw(screen, y, x, "%s", display.c_str());
}

void	Player::shoot(Game& game) {
	BasicProjectile*	bullet;

	bullet = new BasicProjectile(this->x + 1, this->y, RIGHT);
	game.newEntity(bullet);
}

void	Player::update(Game& game) {
	if (this->handle_input(game)) {
		this->shoot(game);	
	}
	if (this->check_collision(game))
		this->nb_lives--;
};

void	Player::setIntput(int c) {
	this->input = c;
}

int	Player::handle_input(Game &game)
{
	if ((this->input == KEY_UP || this->input == 'w') && y > 1)
		y--;
	else if ((this->input == KEY_DOWN || this->input == 's') && y < game.getNbLines() - 2)
		y++;
	else if ((this->input == KEY_RIGHT || this->input == 'd') && x < game.getNbCols() - 2)
		x++;
	else if ((this->input == KEY_LEFT || this->input == 'a') && x > 1)
		x--;
	else if (this->input == ' ')
		return 1;
	return 0;
};
