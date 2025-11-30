/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Enemy.hpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: relaforg <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/29 13:41:18 by relaforg          #+#    #+#             */
/*   Updated: 2025/11/30 08:26:34 by relaforg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ENEMY_HPP
# define ENEMY_HPP

#include "entity.hpp"

class Enemy: public Entity
{
public:
	Enemy(int x, int y, int nb_lives, string display);
	virtual ~Enemy() {};
	bool	check_outbound(Game &game);
};

class BasicEnemy: public Enemy
{
public:
	BasicEnemy(int x, int y, int nb_lives, string display);
	void	render(WINDOW *screen);
	void	update(Game &game);
	void	shoot(Game &game);
	~BasicEnemy() {};
};

class OmniEnemy: public Enemy
{
public:
	OmniEnemy(int x, int y, int nb_lives, string display);
	void	render(WINDOW *screen);
	void	update(Game &game);
	void	shoot(Game &game);
	~OmniEnemy() {};
};

#endif
