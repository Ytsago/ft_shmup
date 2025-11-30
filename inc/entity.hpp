/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   entity.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: relaforg <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/29 10:23:28 by relaforg          #+#    #+#             */
/*   Updated: 2025/11/30 09:38:41 by secros           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ENTITY_H
# define ENTITY_H

#include <string>
#include <ncurses.h>
using namespace std;

enum e_type {
	NONE,
	PLAYER,
	BULLET,
	ENEMY,
};

class Game;

class Entity
{
protected:
	int				x;
	int				y;
	string			display;
	int				nb_lives;
	unsigned		frame;
	e_type			id;

public:
	Entity(int x, int y, int nb_lives, string display);
	Entity(int x, int y, string display);
	Entity(int x, int y);
	Entity();
	virtual	void	render(WINDOW *screen) = 0;
	virtual void	update(Game &game) = 0;
	virtual	void	shoot(Game &game) = 0;
	virtual ~Entity() {};
	int				getHP();
	bool			check_outbound(Game &game);
	bool			check_collision(Game &game);
};

#endif
