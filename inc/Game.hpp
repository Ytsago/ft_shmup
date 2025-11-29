#ifndef GAME_HPP
# define GAME_HPP

#include "entity.hpp"
#include <iostream>
#include <ncurses.h>
#include <vector>

class Game {
	public:
		Game();										//Default constructor
		Game(int nLines, int nCols, int startX, int startY);
		~Game();										//Destructor
		void	init(int nLines, int nCols, int startX, int startY);
		WINDOW*	getWin() const;
	class InitFailedException : public std::exception {
		public:
			virtual const char* what() const throw();
	};

		void	newEntity();
		void	removeEntity();
		void	worldRender();
		void	worldUpdate();

	private:
		int _nLine;
		int _nCols;
		int _startX;
		int _startY;
		std::vector<Entity*>	_entities;	
		WINDOW*	_screen;
};
#endif

