#ifndef ENTITY_H
# define ENTITY_H

#include <string>
#include <ncurses.h>
using namespace std;

enum e_type {
	NONE,
	PLAYER,
	BULLET,
	ENEMY,
};

class Game;

class AEntity
{
protected:
	int				x;
	int				y;
	string			display;
	int				nb_lives;
	unsigned		frame;
	e_type			id;

public:
	AEntity(int x, int y, int nb_lives, string display);
	AEntity(int x, int y, string display);
	AEntity(int x, int y);
	AEntity();
	virtual ~AEntity() {};

	virtual	void	render(WINDOW *screen) = 0;
	virtual void	update(Game &game) = 0;
	virtual	void	shoot(Game &game) = 0;
	virtual void	collide(Game& game) = 0;

	int					getHP();
	const std::string&	getSprite() const;
	bool				check_outbound(Game &game);
	bool				check_collision(Game& game);

	const e_type&		getId() const ;
	const int&			getX() const;
	const int&			getY() const;
};

#endif
