#include "AEnemy.hpp"

AEnemy::AEnemy(int x, int y, int nbLive, std::string display) : AEntity(x, y, nbLive, display) {
	this->id = ENEMY;
}
