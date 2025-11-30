/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   AEntity.cpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: relaforg <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/29 10:25:29 by relaforg          #+#    #+#             */
/*   Updated: 2025/11/30 10:40:07 by secros           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "AEntity.hpp"
#include "Game.hpp"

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
		|| this->y > game.getNbLines() - 1
		|| this->x < 1
		|| this->x > game.getNbCols() - 1)
		return (true);
	return (false);
}

bool	AEntity::check_collision(Game &game)
{
	int	occ;

	occ = 0;
	for (auto *e : game.getEntities()) {
		if (this->x == e->x && this->y == e->y)
			occ++;
		if (occ == 2)
			return (true);
	}
	return (false);
}
