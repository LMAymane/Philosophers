/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aylamiri <aylamiri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/30 23:45:07 by aylamiri          #+#    #+#             */
/*   Updated: 2025/07/14 12:27:48 by aylamiri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "include/philo.h"

void	ft_error_display(char *error_msg)
{
	printf(RED"ERROR : %s\n"RESET, error_msg);
}

int	main(int argc, char **argv)
{
	t_table	*table;

	table = NULL;
	if (!check_input(argc, argv))
		return (EXIT_ERROR);
	if (!init_struct(argc, argv, &table))
	{
		if (table)
		{
			free(table);
			table = NULL;
		}
		ft_error_display("Inavlid argument !");
		return (EXIT_ERROR);
	}
	if (!start_philo_simulation(&table))
	{
		ft_error_display("Simulation Error !");
		ft_cleaning(&table);
		return (EXIT_ERROR);
	}
	ft_cleaning(&table);
	return (0);
}
