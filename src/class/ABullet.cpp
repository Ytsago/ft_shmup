#include "ABullet.hpp"

ABullet::ABullet(int x, int y, int nbLives, Direction dir, std::string display) : AEntity(x, y, nbLives, display), direction(dir) {
	this->id = BULLET;
}

const Direction&	ABullet::getDir() const {
	return this->direction;
}

const e_type&	ABullet::getType() const {
	return this->origine;
}

void	ABullet::setShooter(e_type type) {
	this->origine = type;
}

ABullet::~ABullet() {
}
