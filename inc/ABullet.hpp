#ifndef ABULLET_HPP
# define ABULLET_HPP

# include "AEntity.hpp"

typedef enum
{
	RIGHT,
	LEFT,
	UP,
	DOWN,
	LEFTUP,
	RIGHTUP,
	LEFTDOWN,
	RIGHTDOWN,
} Direction;

class ABullet : public AEntity {
	public:
		ABullet(int x, int y, int nbLives, Direction dir, std::string display);
		~ABullet();
	
		virtual void	render(WINDOW *screen) = 0;
		virtual void	update(Game& game) = 0;
		virtual void	shoot(Game& game) = 0;

		const Direction&	getDir() const;
		const e_type&		getType() const;
		
		void	setShooter(e_type type);
	private:
		Direction	direction;
		e_type		origine;
};
#endif
