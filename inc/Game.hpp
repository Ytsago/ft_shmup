#ifndef GAME_HPP
# define GAME_HPP

#include "entity.hpp"
#include "player.hpp"
#include <ncurses.h>
#include <list>

class Game {
	public:
		Game();										//Default constructor
		Game(int nLines, int nCols, int startX, int startY);
		~Game();										//Destructor
		void	init();
		WINDOW*	getWin() const;
	class InitFailedException : public std::exception {
		public:
			virtual const char* what() const throw();
	};

		void	launch();
		void	newEntity(Entity* element);
		void	removeEntity(Entity* old);
		void	worldRender();
		void	worldUpdate();
		Player	*getPlayer();
		int		getNbCols();
		int		getNbLines();
		void	cleanDead();
		std::list<Entity*>	getEntities();
		int					computeDif();
		

	private:
		int						_nLine;
		int						_nCols;
		int						_startX;
		int						_startY;
		std::list<Entity*>		_allEntities;
		WINDOW*					_screen;
		Player					*player;
		long					_elapsed_time;
		unsigned				_score;
		unsigned long			_frame;
};
#endif

