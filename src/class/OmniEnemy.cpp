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
	game.newEntity(new BasicBullet(this->x - 1, this->y, LEFT));
	game.newEntity(new BasicBullet(this->x + 1, this->y, RIGHT));
	game.newEntity(new BasicBullet(this->x, this->y - 1, UP));
	game.newEntity(new BasicBullet(this->x, this->y + 1, DOWN));
}

void	OmniEnemy::update(Game &game)
{
	if (frame % 20 == 0)
		x--;
	else if (rand() % 15 == 0)
		shoot(game);
	if (this->check_outbound(game) || this->check_collision(game))
		this->nb_lives = 0;
	frame++;
}


OmniEnemy::~OmniEnemy() {
}
