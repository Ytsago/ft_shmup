/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: relaforg <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/29 10:34:06 by relaforg          #+#    #+#             */
/*   Updated: 2025/11/29 11:52:27 by secros           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PLAYER_HPP
# define PLAYER_HPP

#include "entity.hpp"

class Player: public Entity
{
public:
	Player(int x, int y, int nb_lives, string display);
	void	render();
	virtual	void	move();
};

#endif
