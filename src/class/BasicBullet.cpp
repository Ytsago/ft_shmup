#include "BasicBullet.hpp"

const constexpr char BasicBullet::SPRITE[];

BasicBullet::BasicBullet(int x, int y, Direction dir) : ABullet(x, y, LIVES, dir, SPRITE) {

}

BasicBullet::BasicBullet(int x, int y, Direction dir, string display) : ABullet(x, y, LIVES, dir, display) {

}

void	BasicBullet::update(Game& game)
{
	Direction direction = this->getDir();
	(void) game;

	frame++;
	if (frame % 2 == 1)
		return ;
	if (direction == RIGHT)
		this->x++;
	else if (direction == LEFT)
		this->x--;
	else if (direction == UP)
		this->y--;
	else if (direction == DOWN)
		this->y++;
}

void	BasicBullet::collide(Game& game) {
	if (this->check_collision(game) || this->check_outbound(game))
		this->nb_lives--;
}

void	BasicBullet::render(WINDOW* screen) {
	mvwaddstr(screen, this->y, this->x, this->getSprite().c_str());
}

void	BasicBullet::shoot(Game& game) {
	(void) game;
}

BasicBullet::~BasicBullet() {
}
