/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Projectile.hpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: relaforg <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/29 11:03:09 by relaforg          #+#    #+#             */
/*   Updated: 2025/11/29 15:34:08 by secros           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PROJECTILE_HPP
# define PROJECTILE_HPP

#include "entity.hpp"

typedef enum
{
	RIGHT,
	LEFT,
	UP,
	DOWN
} Direction;

class Projectile: public Entity
{
public:
	Projectile(int x, int y);
	virtual void	render(WINDOW *screen);
	virtual void	update(Game& game);
	virtual void	shoot(Game& game) {(void) game;};
	~Projectile() {};
};

class BasicProjectile: public Projectile {
	private:
		Direction direction;

	public:

	void	update(Game& game);
	void	render(WINDOW* screen);
	void	shoot(Game& game);
	BasicProjectile(int x, int y, Direction dir);
	~BasicProjectile() {};
};

#endif
