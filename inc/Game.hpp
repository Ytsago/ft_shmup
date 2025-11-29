#ifndef GAME_HPP
# define GAME_HPP

#include "entity.hpp"
#include "player.hpp"
#include <ncurses.h>
#include <vector>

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
		void	newEntity(Entity* element, std::vector<Entity*> *cat);
		void	removeEntity(Entity* old);
		void	worldRender();
		void	worldUpdate();
		Player	*getPlayer();
		std::vector<Entity*>	*getEntities();
		std::vector<Entity*>	*getBullets();

	private:
		int						_nLine;
		int						_nCols;
		int						_startX;
		int						_startY;
		std::vector<Entity*>	_entities;	
		std::vector<Entity*>	_bullet;	
		WINDOW					*_screen;
		Player					*player;
};
#endif

