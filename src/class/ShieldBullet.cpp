#include "ShieldBullet.hpp"
#include "BasicBullet.hpp"
#include "Game.hpp"

const constexpr char ShieldBullet::SPRITE[];

ShieldBullet::ShieldBullet(int x, int y, Direction dir) : ABullet(x, y, LIVES, dir, SPRITE) {
	this->id = PLAYER;
}

ShieldBullet::~ShieldBullet() {
}

void	ShieldBullet::update(Game& game) {
	(void) game;
	if (this->frame >= 240) {
		this->nb_lives = 0;
	}
	else if (this->frame % 12 == 0)
		this->x++;
	this->frame++;
}

void	ShieldBullet::render(WINDOW* screen) {
	mvwaddstr(screen, this->y, this->x, this->display.c_str());
}

void	ShieldBullet::shoot(Game& game) {
	(void) game;
}
void	ShieldBullet::collide(Game& game) {
	if (this->check_outbound(game))
		this->nb_lives--;
	if (this->check_collision(game)) {
		this->nb_lives--;
	}
}

