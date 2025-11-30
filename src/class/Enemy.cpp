/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Enemy.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: relaforg <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/29 13:46:59 by relaforg          #+#    #+#             */
/*   Updated: 2025/11/30 08:32:07 by relaforg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Enemy.hpp"
#include "entity.hpp"
#include "Projectile.hpp"
#include "Game.hpp"

Enemy::Enemy(int x, int y, int nb_lives, string display) : Entity(x, y, nb_lives, display) {}
BasicEnemy::BasicEnemy(int x, int y, int nb_lives, string display) : Enemy(x, y, nb_lives, display) {}
OmniEnemy::OmniEnemy(int x, int y, int nb_lives, string display) : Enemy(x, y, nb_lives, display) {}

bool	Enemy::check_outbound(Game &game)
{
	if (this->y < 1
		|| this->y > game.getNbLines() - 1
		|| this->x < 1
		|| this->x > game.getNbCols() - 1)
		return (true);
	return (false);
}

void	BasicEnemy::render(WINDOW *screen)
{
	mvwprintw(screen, y, x, "%s", display.c_str());
}

void	BasicEnemy::shoot(Game &game)
{
	game.newEntity(new BasicProjectile(this->x - 1, this->y, LEFT));
}

void	BasicEnemy::update(Game &game)
{
	if (frame % 20 == 0)
		x--;
	else if (rand() % 20 == 19)
		shoot(game);
	if (this->check_outbound(game))
		this->nb_lives = 0;
	frame++;
}

void	OmniEnemy::render(WINDOW *screen)
{
	mvwprintw(screen, y, x, "%s", display.c_str());
}

void	OmniEnemy::shoot(Game &game)
{
	game.newEntity(new BasicProjectile(this->x - 1, this->y, LEFT));
	game.newEntity(new BasicProjectile(this->x - 1, this->y, RIGHT));
	game.newEntity(new BasicProjectile(this->x - 1, this->y, UP));
	game.newEntity(new BasicProjectile(this->x - 1, this->y, DOWN));
}

void	OmniEnemy::update(Game &game)
{
	if (frame % 20 == 0)
		x--;
	else if (rand() % 15 == 0)
		shoot(game);
	if (this->check_outbound(game))
		this->nb_lives = 0;
	frame++;
}
