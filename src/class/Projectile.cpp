/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Projectile.cpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: relaforg <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/29 11:08:44 by relaforg          #+#    #+#             */
/*   Updated: 2025/11/29 11:37:03 by relaforg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <ncurses.h>
#include "Projectile.hpp"

void	BasicProjectile::move()
{
	if (direction == RIGHT)
		x++;
	else if (direction == LEFT)
		x--;
	else if (direction == UP)
		x--;
	else if (direction == DOWN)
		x++;
}

void	BasicProjectile::render()
{
	mvprintw(y, x, "%s", display.c_str());
}
