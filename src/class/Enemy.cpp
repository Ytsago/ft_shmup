/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Enemy.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: relaforg <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/29 13:46:59 by relaforg          #+#    #+#             */
/*   Updated: 2025/11/29 14:25:53 by relaforg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Enemy.hpp"
#include "entity.hpp"
#include "Projectile.hpp"
#include "Game.hpp"

Enemy::Enemy(int x, int y, int nb_lives, string display) : Entity(x, y, nb_lives, display) {}
BasicEnemy::BasicEnemy(int x, int y, int nb_lives, string display) : Enemy(x, y, nb_lives, display) {}

void	BasicEnemy::render(WINDOW *screen)
{
	mvwprintw(screen, y, x, "%s", display.c_str());
}

void	BasicEnemy::shoot(Game &game)
{
	game.getEntities().push_back(new BasicProjectile(x - 1, y));
}

void	BasicEnemy::update(Game &game)
{
	int	choice = rand() % 5;
	if (choice == 0)
		shoot(game);
	else
		x--;
}
