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
	mvwprintw(screen, y, x, "%s", display.c_str());
}

void	BasicEnemy::shoot(Game &game)
{
	game.newEntity(new BasicBullet(this->x - 1, this->y, LEFT));
}

void	BasicEnemy::update(Game &game)
{
	if (frame % 20 == 0)
		x--;
	else if (rand() % 20 == 19)
		shoot(game);
	if (this->check_outbound(game) || this->check_collision(game))
		this->nb_lives = 0;
	frame++;
}

BasicEnemy::~BasicEnemy() {
}
