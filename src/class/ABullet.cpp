#include "ABullet.hpp"

ABullet::ABullet(int x, int y, Direction dir) : AEntity(x, y), direction(dir) {
	this->id = BULLET;
}

ABullet::ABullet(int x, int y, Direction dir, string display) : AEntity(x, y, display), direction(dir) {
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
