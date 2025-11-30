#ifndef OMNIENEMY_HPP
# define OMNIENEMY_HPP

#include "AEnemy.hpp"

class OmniEnemy : public AEnemy {
	public:
		~OmniEnemy();
		OmniEnemy(int x, int y, int nbLives, std::string display);
		OmniEnemy(int x, int y ,int nbLives);
		OmniEnemy(int x, int y);

		void	render(WINDOW *screen);
		void	update(Game &game);
		void	shoot(Game &game);
		void	collide(Game& game);

	private:
		const static char constexpr SPRITE[] = "O";
		const static int			LIVES = 1;
		int						variant;

};
#endif
