/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Projectile.cpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: relaforg <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/29 11:08:44 by relaforg          #+#    #+#             */
/*   Updated: 2025/11/29 14:25:09 by secros           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <ncurses.h>
#include "Projectile.hpp"
#include "Game.hpp"

Projectile::Projectile(int x, int y): Entity(x, y) {};
BasicProjectile::BasicProjectile(int x, int y, Direction dir): Projectile(x, y)
{
	direction = dir;
}

void	Projectile::update(Game& game) {};
void	Projectile::render(WINDOW *screen) {};

void	BasicProjectile::update(Game& game)
{
	if (direction == RIGHT)
		x++;
	else if (direction == LEFT)
		x--;
	else if (direction == UP)
		x--;
	else if (direction == DOWN)
		x++;
	(void) game;
}

void	BasicProjectile::render(WINDOW* screen)
{
	mvwprintw(screen, y, x, "%s", display.c_str());
}
