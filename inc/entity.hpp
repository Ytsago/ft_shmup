/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   entity.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: relaforg <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/29 10:23:28 by relaforg          #+#    #+#             */
/*   Updated: 2025/11/29 11:53:21 by secros           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ENTITY_H
# define ENTITY_H

#include <string>
using namespace std;

class Entity
{
protected:
	int		x;
	int		y;
	string	display;
	int		nb_lives;

public:
	Entity(int x, int y, int nb_lives, string display);
	Entity(int x, int y, string display);
	Entity(int x, int y);
	Entity();
	virtual	void	move() = 0;
	virtual	void	render() = 0;
};

#endif
