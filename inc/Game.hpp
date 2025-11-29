#ifndef GAME_HPP
# define GAME_HPP

#include <iostream>
#include <ncurses.h>

class Game {
	public:
		Game(int nLines, int nCols, int startX, int startY);										//Default constructor
		~Game();										//Destructor
		Game(const Game &other);				//Copy constructor
		Game &operator=(const Game &other);	//Copy operator
	class InitFailedException : public std::exception {
		public:
			virtual const char* what() const throw();
	};
	private:
		WINDOW*	_screen;
};
#endif
