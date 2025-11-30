/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   entity.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: relaforg <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/29 10:25:29 by relaforg          #+#    #+#             */
/*   Updated: 2025/11/30 10:21:52 by relaforg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "entity.hpp"
#include "Game.hpp"

Entity::Entity(int x, int y, string display)
{
	this->x = x;
	this->y = y;
	this->display = display;
	this->nb_lives = 1;
	this->frame = 0;
	this->id = NONE; 
}

Entity::Entity(int x, int y)
{
	this->x = x;
	this->y = y;
	this->display = "NULL";
	this->nb_lives = 1;
	this->frame = 0;
	this->id = NONE; 
}

Entity::Entity(int x, int y, int nb_lives, string display)
{
	this->x = x;
	this->y = y;
	this->display = display;
	this->nb_lives = nb_lives;
	this->frame = 0;
	this->id = NONE; 
}

Entity::Entity()
{
	this->x = 0;
	this->y = 0;
	this->display = "NULL";
	this->nb_lives = 1;
	this->frame = 0;
	this->id = NONE; 
}

int	Entity::getHP()
{
	return (this->nb_lives);
}

bool	Entity::check_outbound(Game &game)
{
	if (this->y < 1
		|| this->y > game.getNbLines() - 2
		|| this->x < 1
		|| this->x > game.getNbCols() - 2)
		return (true);
	return (false);
}

bool	Entity::check_collision(Game &game)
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
