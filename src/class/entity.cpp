/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   entity.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: relaforg <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/29 10:25:29 by relaforg          #+#    #+#             */
/*   Updated: 2025/11/29 16:31:36 by relaforg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "entity.hpp"

Entity::Entity(int x, int y, string display)
{
	this->x = x;
	this->y = y;
	this->display = display;
	this->nb_lives = 1;
	this->frame = 0;
}

Entity::Entity(int x, int y)
{
	this->x = x;
	this->y = y;
	this->display = "NULL";
	this->nb_lives = 1;
	this->frame = 0;
}

Entity::Entity(int x, int y, int nb_lives, string display)
{
	this->x = x;
	this->y = y;
	this->display = display;
	this->nb_lives = nb_lives;
	this->frame = 0;
}

Entity::Entity()
{
	this->x = 0;
	this->y = 0;
	this->display = "NULL";
	this->nb_lives = 1;
	this->frame = 0;
}
