/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Projectile.cpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: relaforg <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/29 11:08:44 by relaforg          #+#    #+#             */
/*   Updated: 2025/11/30 09:40:13 by secros           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <ncurses.h>
#include "Projectile.hpp"
#include "Game.hpp"

Projectile::Projectile(int x, int y): Entity(x, y, "-") {
	this->id = BULLET;
};

BasicProjectile::BasicProjectile(int x, int y, Direction dir): Projectile(x, y)
{
	direction = dir;
}

void	Projectile::update(Game& game) {
	(void) game;
};
void	Projectile::render(WINDOW *screen) {
	(void) screen;
};

void	BasicProjectile::update(Game& game)
{
	if (direction == RIGHT)
		this->x++;
	else if (direction == LEFT)
		this->x--;
	else if (direction == UP)
		this->y--;
	else if (direction == DOWN)
		this->y++;
	if (this->check_outbound(game))
		this->nb_lives = 0;
}

void	BasicProjectile::render(WINDOW* screen) {
	mvwaddstr(screen, this->y, this->x, "-");
}

void	BasicProjectile::shoot(Game& game) {
	(void) game;
}
