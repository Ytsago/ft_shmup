#ifndef FRAGBULLET_HPP
# define FRAGBULLET_HPP

#include "ABullet.hpp"

class FragBullet : public ABullet {
	public:
		FragBullet(int x, int y, Direction dir);										//Default constructor
		~FragBullet();										//Destructor
		
		void	update(Game& game);
		void	render(WINDOW* screen);
		void	shoot(Game& game);
		void	collide(Game& game);

	private:
		const static constexpr char SPRITE[] = "o";
		const static int			LIVES = 1;

};
#endif
