#include "OmniEnemy.hpp"
#include "BasicBullet.hpp"
#include "Game.hpp"

const char constexpr OmniEnemy::SPRITE[];

OmniEnemy::OmniEnemy(int x, int y, int nbLives, std::string display) : AEnemy(x, y, nbLives, display) {
	this->variant = rand() % 2;
}

OmniEnemy::OmniEnemy(int x, int y ,int nbLives) : AEnemy(x, y, nbLives, SPRITE) {
	this->variant = rand() % 2;
}

OmniEnemy::OmniEnemy(int x, int y) : AEnemy(x, y, LIVES, SPRITE) {
	this->variant = rand() % 2;
}

void	OmniEnemy::render(WINDOW *screen)
{
	mvwprintw(screen, y, x, "%s", display.c_str());
}

void	OmniEnemy::shoot(Game &game)
{
	BasicBullet*	leftBullet;
	BasicBullet*	rightBullet;
	BasicBullet*	upBullet;
	BasicBullet*	downBullet;

	if (!this->variant)
	{
		leftBullet = new BasicBullet(this->x - 1, this->y, LEFT);
		rightBullet = new BasicBullet(this->x + 1, this->y, RIGHT);
		upBullet = new BasicBullet(this->x, this->y - 1, UP);
		downBullet = new BasicBullet(this->x, this->y + 1, DOWN);
	}
	else
	{
		leftBullet = new BasicBullet(this->x - 1, this->y - 1, LEFTUP);
		rightBullet = new BasicBullet(this->x + 1, this->y - 1, RIGHTUP);
		upBullet = new BasicBullet(this->x - 1, this->y + 1, LEFTDOWN);
		downBullet = new BasicBullet(this->x + 1, this->y + 1, RIGHTDOWN);
	}

	leftBullet->setShooter(ENEMY);
	rightBullet->setShooter(ENEMY);
	upBullet->setShooter(ENEMY);
	downBullet->setShooter(ENEMY);

	game.newEntity(leftBullet, ENEMY);
	game.newEntity(rightBullet, ENEMY);
	game.newEntity(upBullet, ENEMY);
	game.newEntity(downBullet, ENEMY);
}

void	OmniEnemy::collide(Game& game) {
	if (this->check_collision(game) || this->check_outbound(game))
		this->nb_lives--;
	if (this->check_outbound(game))
		game.addToScore(-75);
	else if (this->check_collision(game))
		game.addToScore(150);
}

void	OmniEnemy::update(Game &game)
{
	if (frame % 20 == 0)
		x--;
	if (frame % 60 == 0)
		shoot(game);
	frame++;
}


OmniEnemy::~OmniEnemy() {
}
