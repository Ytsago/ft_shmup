#ifndef GAME_HPP
# define GAME_HPP

#include "AEntity.hpp"
#include "Player.hpp"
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
		void	newEntity(AEntity* element, e_type type);
		void	removeEntity(AEntity* old);

		void	worldRender();
		void	worldUpdate();
		void	worldCollide();

		Player	*getPlayer();
		int		getNbCols();
		int		getNbLines();
		void	cleanDead();
		void	genNewEnemy();

		int						computeDif();
		std::list<AEntity*>&	getFriends();
		std::list<AEntity*>&	getFoes();
		void					addToScore(int incr);
		void	resizeWindow();
		

	private:
		unsigned				_difficulty;
		int						_nLine;
		int						_nCols;
		int						_startX;
		int						_startY;
		std::list<AEntity*>		_friends;
		std::list<AEntity*>		_foes;
		WINDOW*					_screen;
		Player					*player;
		long					_elapsed_time;
		int						_score;
		unsigned long			_frame;
};
#endif
