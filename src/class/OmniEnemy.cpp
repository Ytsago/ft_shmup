#include "OmniEnemy.hpp"
#include "BasicBullet.hpp"
#include "Game.hpp"

const char constexpr OmniEnemy::SPRITE[];

OmniEnemy::OmniEnemy(int x, int y, int nbLives, std::string display) : AEnemy(x, y, nbLives, display) {

}

OmniEnemy::OmniEnemy(int x, int y ,int nbLives) : AEnemy(x, y, nbLives, SPRITE) {
	
}

OmniEnemy::OmniEnemy(int x, int y) : AEnemy(x, y, LIVES, SPRITE) {

}

void	OmniEnemy::render(WINDOW *screen)
{
	mvwprintw(screen, y, x, "%s", display.c_str());
}

void	OmniEnemy::shoot(Game &game)
{
	BasicBullet*	leftBullet = new BasicBullet(this->x - 1, this->y, LEFT);
	BasicBullet*	rightBullet = new BasicBullet(this->x + 1, this->y, LEFT);
	BasicBullet*	upBullet = new BasicBullet(this->x, this->y - 1, LEFT);
	BasicBullet*	downBullet = new BasicBullet(this->x, this->y + 1, LEFT);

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
}

void	OmniEnemy::update(Game &game)
{
	if (frame % 20 == 0)
		x--;
	else if (rand() % 15 == 0)
		shoot(game);
	frame++;
}


OmniEnemy::~OmniEnemy() {
}
