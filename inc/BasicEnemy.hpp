#ifndef BASICENEMY_HPP
# define BASICENEMY_HPP

#include "AEnemy.hpp"
#include "BasicBullet.hpp"

class BasicEnemy : public AEnemy {
	public:
		BasicEnemy(int x, int y, int nbLives, string display);
		BasicEnemy(int x, int y, int nbLives);
		~BasicEnemy();

		void	render(WINDOW *screen);
		void	update(Game &game);
		void	shoot(Game &game);

	private:

};
#endif
