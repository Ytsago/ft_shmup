#include "BasicEnemy.hpp"
#include "Game.hpp"

const char constexpr BasicEnemy::SPRITE[];

BasicEnemy::BasicEnemy(int x, int y, int nbLives, std::string display) : AEnemy(x, y, nbLives, display) {
}

BasicEnemy::BasicEnemy(int x, int y, int nbLives) : AEnemy(x, y, nbLives, SPRITE) {

};

BasicEnemy::BasicEnemy(int x, int y) : AEnemy(x, y, LIVES, SPRITE) {

}

void	BasicEnemy::render(WINDOW *screen)
{
	mvwaddstr(screen, y, x, display.c_str());
}

void	BasicEnemy::shoot(Game &game)
{
	BasicBullet*	bullet = new BasicBullet(this->x - 1, this->y, LEFT);

	bullet->setShooter(ENEMY);
	game.newEntity(bullet, ENEMY);
}

void	BasicEnemy::collide(Game& game) {
	if (this->check_collision(game) || this->check_outbound(game))
		this->nb_lives--;
}

void	BasicEnemy::update(Game &game)
{
	if (this->nb_lives == 0)
		return ;
	if (frame % 20 == 0)
		x--;
	else if (rand() % 20 == 19)
		shoot(game);
	frame++;
}

BasicEnemy::~BasicEnemy() {
}
