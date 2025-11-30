#include "FastEnemy.hpp"
#include "Game.hpp"

const char constexpr FastEnemy::SPRITE[];

FastEnemy::FastEnemy(int x, int y, int nbLives, std::string display) : AEnemy(x, y, nbLives, display) {

}

FastEnemy::FastEnemy(int x, int y ,int nbLives) : AEnemy(x, y, nbLives, SPRITE) {
	
}

FastEnemy::FastEnemy(int x, int y) : AEnemy(x, y, LIVES, SPRITE) {

}

void	FastEnemy::render(WINDOW *screen)
{
	mvwprintw(screen, y, x, "%s", display.c_str());
}

void	FastEnemy::shoot(Game &game)
{
	(void) game;
}

void	FastEnemy::collide(Game& game) {
	if (this->check_collision(game) || this->check_outbound(game))
		this->nb_lives--;
	if (this->check_outbound(game))
		game.addToScore(-150);
	else if (this->check_collision(game))
		game.addToScore(300);
}

void	FastEnemy::update(Game &game)
{
	(void) game;
	if (frame % 2 == 0)
		x--;
	frame++;
}


FastEnemy::~FastEnemy() {
}
