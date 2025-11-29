/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   entity.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: relaforg <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/29 10:23:28 by relaforg          #+#    #+#             */
/*   Updated: 2025/11/29 17:01:38 by secros           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ENTITY_H
# define ENTITY_H

class Game;

#include <string>
#include <ncurses.h>
using namespace std;

class Game;

class Entity
{
protected:
	int			x;
	int			y;
	string		display;
	int			nb_lives;
	unsigned	frame;

public:
	Entity(int x, int y, int nb_lives, string display);
	Entity(int x, int y, string display);
	Entity(int x, int y);
	Entity();
	virtual	void	render(WINDOW *screen) = 0;
	virtual void	update(Game &game) = 0;
	virtual	void	shoot(Game &game) = 0;
	virtual ~Entity() {};
};

#endif
