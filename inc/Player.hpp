/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Player.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: relaforg <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/29 10:34:06 by relaforg          #+#    #+#             */
/*   Updated: 2025/11/30 17:59:07 by secros           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PLAYER_HPP
# define PLAYER_HPP

#include "AEntity.hpp"
#include "ABullet.hpp"

enum Weapon
{
	BASIC,
	AUTO,
	FRAG,
	WEAPON_COUNT
};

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
		string	getWeaponName();

	private:
		int		input;
		long	last_shoot;
		Weapon	weapon;
		long	full_act;
		Direction	dir;
};

#endif
