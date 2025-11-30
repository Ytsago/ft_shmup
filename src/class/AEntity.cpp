/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   AEntity.cpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: relaforg <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/29 10:25:29 by relaforg          #+#    #+#             */
/*   Updated: 2025/11/30 20:42:52 by secros           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "AEntity.hpp"
#include "Game.hpp"
#include "ABullet.hpp"

AEntity::AEntity(int x, int y, string display)
{
	this->x = x;
	this->y = y;
	this->display = display;
	this->nb_lives = 1;
	this->frame = 0;
	this->id = NONE; 
}

AEntity::AEntity(int x, int y)
{
	this->x = x;
	this->y = y;
	this->display = "NULL";
	this->nb_lives = 1;
	this->frame = 0;
	this->id = NONE; 
}

AEntity::AEntity(int x, int y, int nb_lives, string display)
{
	this->x = x;
	this->y = y;
	this->display = display;
	this->nb_lives = nb_lives;
	this->frame = 0;
	this->id = NONE; 
}

AEntity::AEntity()
{
	this->x = 0;
	this->y = 0;
	this->display = "NULL";
	this->nb_lives = 1;
	this->frame = 0;
	this->id = NONE; 
}

int	AEntity::getHP()
{
	return (this->nb_lives);
}

const std::string& AEntity::getSprite() const {
	return this->display;
}

bool	AEntity::check_outbound(Game &game)
{
	if (this->y < 1
		|| this->y > game.getNbLines() - 2
		|| this->x < 1
		|| this->x > game.getNbCols() - 2)
		return (true);
	return (false);
}

bool	AEntity::check_collision(Game &game)
{
	std::list<AEntity*>	lst;
	
	switch (this->id) {
		case NONE:
			return false;
			break;
		case PLAYER:
			lst = game.getFoes();
			break;
		case ENEMY:
			lst = game.getFriends();
			break;
		case BULLET:
			ABullet*	bullet = dynamic_cast<ABullet*>(this);
			if (bullet->getType() == ENEMY)
				lst = game.getFriends();
			else
				lst = game.getFoes();
			break;
	}

	for (auto *e : lst) {
		if (e->id == BULLET && this->id == BULLET)
			continue;
		if (this->x == e->x && this->y == e->y)
			return (true);
	}
	return (false);
}

const int&			AEntity::getX() const {
	return this->x;
}

const int&			AEntity::getY() const {
	return this->y;
}

const e_type&	AEntity::getId() const {
	return this->id;
}
