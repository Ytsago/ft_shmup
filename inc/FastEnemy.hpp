#ifndef FASTENEMY_HPP
# define FASTENEMY_HPP

#include "AEnemy.hpp"

class FastEnemy : public AEnemy {
	public:
		~FastEnemy();
		FastEnemy(int x, int y, int nbLives, std::string display);
		FastEnemy(int x, int y ,int nbLives);
		FastEnemy(int x, int y);

		void	render(WINDOW *screen);
		void	update(Game &game);
		void	shoot(Game &game);
		void	collide(Game& game);

	private:
		const static char constexpr SPRITE[] = "C";
		const static int			LIVES = 1;

};
#endif
