#ifndef AENEMY_HPP
# define AENEMY_HPP

#include "AEntity.hpp"

class AEnemy : public AEntity {
	public:
		AEnemy(int x, int y, int nbLive, std::string display);
		virtual ~AEnemy() {};
	private:
};
#endif
