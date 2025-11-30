#ifndef BASICBULLET_HPP
# define BASICBULLET_HPP

#include "ABullet.hpp"

class BasicBullet : public ABullet {
	public:
		BasicBullet(int x, int y, Direction dir);
		BasicBullet(int x, int y, Direction dir, string display);
		~BasicBullet();
		
		void	update(Game& game);
		void	render(WINDOW* screen);
		void	shoot(Game& game);
		void	collide(Game& game);

	private:
		const static constexpr char SPRITE[] = "+";
		const static int			LIVES = 1;

};
#endif
