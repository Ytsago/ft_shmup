/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Enemy.hpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: relaforg <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/29 13:41:18 by relaforg          #+#    #+#             */
/*   Updated: 2025/11/29 14:18:55 by relaforg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ENEMY_HPP
# define ENEMY_HPP

#include "entity.hpp"

class Enemy: public Entity
{
public:
	Enemy(int x, int y, int nb_lives, string display);
};

class BasicEnemy: public Enemy
{
public:
	BasicEnemy(int x, int y, int nb_lives, string display);
	void	move();
	void	render(WINDOW *screen);
	void	update(Game &game);
	void	shoot(Game &game);
};

#endif
