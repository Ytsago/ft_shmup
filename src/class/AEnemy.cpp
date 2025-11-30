#include "AEnemy.hpp"

AEnemy::AEnemy(int x, int y, int nbLive, std::string display) : AEntity(x, y, nbLive, display) {
	this->id = ENEMY;
}

AEnemy::AEnemy(int x, int y, int nbLive, const char display[]) : AEntity(x, y, nbLive, std::string(display)) {
	this->id = ENEMY;
}
