/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Projectile.hpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: relaforg <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/29 11:03:09 by relaforg          #+#    #+#             */
/*   Updated: 2025/11/29 14:27:52 by relaforg         ###   ########.fr       */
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
	void	render(WINDOW *screen);
	void	update(Game *game);

};

class BasicProjectile: public Projectile
{
private:
	Direction direction;

public:
	BasicProjectile(int x, int y, Direction dir);
	void	update();
	void	render();
};

#endif
