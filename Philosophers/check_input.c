/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_input.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aylamiri <aylamiri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/01 00:48:10 by aylamiri          #+#    #+#             */
/*   Updated: 2025/07/14 12:59:56 by aylamiri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "include/philo.h"

static int	is_whitespace(char c)
{
	return (c == ' ' || (c >= 9 && c <= 13));
}

static int	checker(char *str)
{
	int	i;

	i = 0;
	if (str[i] == '+')
		i++;
	while (str[i] && is_whitespace(str[i]))
		i++;
	while (str[i])
	{
		if (!ft_isdigit(str[i]))
		{
			ft_error_display("Please enter valid arguments");
			return (0);
		}
		i++;
	}
	return (1);
}

int	check_input(int ac, char **av)
{
	int	i;

	i = 1;
	if (ac != 5 && ac != 6)
	{
		ft_error_display("Please enter a valid number of arguments");
		return (0);
	}
	while (i < ac)
	{
		if (checker(av[i]) == 0)
			return (0);
		i++;
	}
	return (1);
}
