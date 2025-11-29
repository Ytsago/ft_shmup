/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   entity.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: relaforg <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/29 10:23:28 by relaforg          #+#    #+#             */
/*   Updated: 2025/11/29 10:39:22 by relaforg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ENTITY_H
# define ENTITY_H

#include <string>
using namespace std;

class Entity
{
private:
	int		x;
	int		y;
	string	display;

public:
	Entity(int x, int y, string display);
	Entity(int x, int y);
	virtual	void	move(int x, int y);
};

#endif
