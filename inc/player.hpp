/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: relaforg <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/29 10:34:06 by relaforg          #+#    #+#             */
/*   Updated: 2025/11/29 16:53:57 by relaforg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PLAYER_HPP
# define PLAYER_HPP

#include "entity.hpp"

class Player: public Entity
{
public:
	Player(int x, int y, int nb_lives, string display);

	virtual void	shoot(Game& game);
	void	update(Game& game);
	virtual void	render(WINDOW *screen);
	int		handle_input(Game &game);
	void	setIntput(int c);
	~Player() {};

private:
	int	input;
};

#endif
