/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Projectile.hpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: relaforg <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/29 11:03:09 by relaforg          #+#    #+#             */
/*   Updated: 2025/11/29 11:34:56 by relaforg         ###   ########.fr       */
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

class BasicProjectile: public Projectile
{
private:
	Direction direction;

public:
	void	move();
	void	render();
};

#endif
