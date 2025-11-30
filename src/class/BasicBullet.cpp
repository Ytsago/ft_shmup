#include "BasicBullet.hpp"

const constexpr char BasicBullet::SPRITE[];

BasicBullet::BasicBullet(int x, int y, Direction dir) : ABullet(x, y, LIVES, dir, SPRITE) {

}

BasicBullet::BasicBullet(int x, int y, Direction dir, string display) : ABullet(x, y, LIVES, dir, display) {

}

void	BasicBullet::update(Game& game)
{
	(void) game;

	frame++;
	if (frame % 2 == 1)
		return ;
	switch (this->getDir()) {
		case UP:
			this->y--;
			break;
		case LEFT:
			this->x--;
			break;
		case RIGHT:
			this->x++;
			break;
		case DOWN:
			this->y++;
			break;
		case LEFTUP:
			if (frame % 3 == 0)
				return ;
			this->x--;
			this->y--;
			break;
		case RIGHTUP:
			if (frame % 3 == 0)
				return ;
			this->x++;
			this->y--;
			break;
		case LEFTDOWN:
			if (frame % 3 == 0)
				return ;
			this->x--;
			this->y++;
			break;
		case RIGHTDOWN:
			if (frame % 3 == 0)
				return ;
			this->x++;
			this->y++;
			break;
	}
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
