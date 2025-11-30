#include "FragBullet.hpp"
#include "BasicBullet.hpp"
#include "Game.hpp"

const constexpr char FragBullet::SPRITE[];

FragBullet::FragBullet(int x, int y, Direction dir) : ABullet(x, y, LIVES, dir, SPRITE) {
}

FragBullet::~FragBullet() {
}

void	FragBullet::update(Game& game) {
	if (this->frame >= 120) {
		this->shoot(game);
		this->nb_lives = 0;
	}
	else if (this->frame % 5 == 0)
		this->x++;
	this->frame++;
}

void	FragBullet::render(WINDOW* screen) {
	mvwaddstr(screen, this->y, this->x, this->display.c_str());
}

void	FragBullet::shoot(Game& game) {
	BasicBullet*	leftBullet = new BasicBullet(this->x - 1, this->y, LEFT);
	BasicBullet*	rightBullet = new BasicBullet(this->x + 1, this->y, RIGHT);
	BasicBullet*	upBullet = new BasicBullet(this->x, this->y - 1, UP);
	BasicBullet*	downBullet = new BasicBullet(this->x, this->y + 1, DOWN);
	BasicBullet*	leftUpBullet = new BasicBullet(this->x - 1, this->y - 1, LEFTUP);
	BasicBullet*	rightUpBullet = new BasicBullet(this->x + 1, this->y - 1, RIGHTUP);
	BasicBullet*	leftDownBullet = new BasicBullet(this->x - 1, this->y + 1, LEFTDOWN);
	BasicBullet*	rightDownBullet = new BasicBullet(this->x + 1, this->y + 1, RIGHTDOWN);

	leftBullet->setShooter(PLAYER);
	rightBullet->setShooter(PLAYER);
	upBullet->setShooter(PLAYER);
	downBullet->setShooter(PLAYER);
	leftUpBullet->setShooter(PLAYER);
	rightUpBullet->setShooter(PLAYER);
	leftDownBullet->setShooter(PLAYER);
	rightDownBullet->setShooter(PLAYER);


	game.newEntity(leftBullet, PLAYER);
	game.newEntity(rightBullet, PLAYER);
	game.newEntity(upBullet, PLAYER);
	game.newEntity(downBullet, PLAYER);
	game.newEntity(leftUpBullet, PLAYER);
	game.newEntity(rightUpBullet, PLAYER);
	game.newEntity(leftDownBullet, PLAYER);
	game.newEntity(rightDownBullet, PLAYER);

}
void	FragBullet::collide(Game& game) {
	if (this->check_outbound(game))
		this->nb_lives--;
	if (this->check_collision(game)) {
		this->shoot(game);
		this->nb_lives--;
	}
}

