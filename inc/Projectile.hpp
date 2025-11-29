/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Projectile.hpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: relaforg <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/29 11:03:09 by relaforg          #+#    #+#             */
/*   Updated: 2025/11/29 14:26:47 by secros           ###   ########.fr       */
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

};

class BasicProjectile: public Projectile {
	private:
		Direction direction;

	public:

	virtual void	update(Game& game);
	virtual void	render(WINDOW* screen);
	virtual void	shoot(Game& game);
};

#endif
