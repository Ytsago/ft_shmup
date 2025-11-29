/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   entity.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: relaforg <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/29 10:25:29 by relaforg          #+#    #+#             */
/*   Updated: 2025/11/29 10:32:56 by relaforg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "entity.hpp"

Entity::Entity(int x, int y, string display)
{
	this->x = x;
	this->y = y;
	this->display = display;
}

Entity::Entity(int x, int y)
{
	this->x = x;
	this->y = y;
	this->display = "NULL";
}
