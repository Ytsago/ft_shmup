#include <ncurses.h>
#include "Player.hpp"
#include "Game.hpp"
#include "BasicBullet.hpp"
#include "FragBullet.hpp"
#include "ShieldBullet.hpp"

Player::Player(int x, int y, int nb_lives, string display) : AEntity(x, y, nb_lives, display) {
	this->input = 0;
	this->id = PLAYER;	
	this->weapon = BASIC;
	this->last_shoot = 0;
}

void	Player::render(WINDOW *screen)
{
	mvwprintw(screen, y, x, "%s", display.c_str());
}

void	Player::shoot(Game& game) {
	ABullet*	bullet;

	if (this->weapon == FRAG)
		bullet = new FragBullet(this->x + 1, this->y, RIGHT);
	else if (this->weapon == SHIELD)
		bullet = new ShieldBullet(this->x + 1, this->y, RIGHT);
	else
		bullet = new BasicBullet(this->x + 1, this->y, RIGHT);

	bullet->setShooter(PLAYER);
	game.newEntity(bullet, PLAYER);
	this->last_shoot = this->frame;
}

void	Player::update(Game& game) {
	this->frame++;
	if (this->weapon == AUTO)
	{
		this->full_act++;
		if (this->full_act > 120)
			this->weapon = BASIC;
	}
	else if (this->weapon == FRAG) {
		this->full_act = 0;
		if (this->handle_input(game) && this->frame - this->last_shoot > 45) 
			this->shoot(game);	
		return ;
	}
	else if (this->weapon == SHIELD) {
		this->full_act = 0;
		if (this->handle_input(game) && this->frame - this->last_shoot > 60)
			this->shoot(game);
		return ;
	}
	else
		this->full_act = 0;
	if (this->handle_input(game) && (this->frame - this->last_shoot > 15 || this->weapon == AUTO)) {
		this->shoot(game);	
	}
};

void	Player::setIntput(int c) {
	this->input = c;
}

void	Player::collide(Game& game) {
	if (this->check_collision(game))
		this->nb_lives--;
}


int	Player::handle_input(Game &game)
{
	if ((this->input == KEY_UP || this->input == 'w') && y > 1)
	{
		y--;
		this->dir = UP;
		// this->display = "^";
	}
	else if ((this->input == KEY_DOWN || this->input == 's') && y < game.getNbLines() - 2)
	{
		y++;
		this->dir = DOWN;
		// this->display = "v";
	}
	else if ((this->input == KEY_RIGHT || this->input == 'd') && x < 10)
	{
		x++;
		this->dir = RIGHT;
		// this->display = ">";
	}
	else if ((this->input == KEY_LEFT || this->input == 'a') && x > 1)
	{
		x--;
		this->dir = LEFT;
		// this->display = "<";
	}
	else if (this->input == ' ')
		return 1;
	else if (this->input == 'n')
		this->weapon = static_cast<Weapon>((this->weapon + 1) % WEAPON_COUNT);
	return 0;
};

string	Player::getWeaponName()
{
	switch (this->weapon)
	{
		case (BASIC):
			return ("Basic");
		case (AUTO):
			return ("Full Auto");
		case (FRAG):
			return ("Frag Gun");
		case (SHIELD):
			return ("Shield Gun");
		case (WEAPON_COUNT):
			return ("NON");
	}
}
