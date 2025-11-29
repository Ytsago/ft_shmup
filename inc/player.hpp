/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: relaforg <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/29 10:34:06 by relaforg          #+#    #+#             */
/*   Updated: 2025/11/29 13:58:06 by relaforg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PLAYER_HPP
# define PLAYER_HPP

#include "entity.hpp"

class Player: public Entity
{
public:
	Player(int x, int y, int nb_lives, string display);
	void	render(WINDOW *screen);
	void	move();
	void	update(Game &game);
	void	handle_input(int c, int nbLines, int nbCols);
};

#endif
