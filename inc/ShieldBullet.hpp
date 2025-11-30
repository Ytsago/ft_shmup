#ifndef ShieldBullet_HPP
# define ShieldBullet_HPP

#include "ABullet.hpp"

class ShieldBullet : public ABullet {
	public:
		ShieldBullet(int x, int y, Direction dir);										//Default constructor
		~ShieldBullet();										//Destructor
		
		void	update(Game& game);
		void	render(WINDOW* screen);
		void	shoot(Game& game);
		void	collide(Game& game);

	private:
		const static constexpr char SPRITE[] = "]";
		const static int			LIVES = 3;

};
#endif
