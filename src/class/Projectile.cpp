/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Projectile.cpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: relaforg <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/29 11:08:44 by relaforg          #+#    #+#             */
/*   Updated: 2025/11/29 14:28:06 by relaforg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <ncurses.h>
#include "Projectile.hpp"

Projectile::Projectile(int x, int y): Entity(x, y) {};
BasicProjectile::BasicProjectile(int x, int y, Direction dir): Projectile(x, y)
{
	direction = dir;
}

void	Projectile::update(Game *game) {};
void	Projectile::render(WINDOW *screen) {};

void	BasicProjectile::update()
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
