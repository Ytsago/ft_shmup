/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Player.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: relaforg <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/29 10:34:06 by relaforg          #+#    #+#             */
/*   Updated: 2025/11/30 14:37:58 by secros           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PLAYER_HPP
# define PLAYER_HPP

#include "BasicBullet.hpp"

class Player: public AEntity {
	public:
		Player(int x, int y, int nb_lives, string display);
		~Player() {};

		void	shoot(Game& game);
		void	update(Game& game);
		void	render(WINDOW *screen);
		void	collide(Game& game);

		int		handle_input(Game &game);
		void	setIntput(int c);

	private:
		int	input;
};

#endif
