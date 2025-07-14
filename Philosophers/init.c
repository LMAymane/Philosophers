/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aylamiri <aylamiri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/07 22:31:19 by aylamiri          #+#    #+#             */
/*   Updated: 2025/07/14 12:57:37 by aylamiri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "include/philo.h"

static int	input_checker(t_table *table)
{
	if (table->num_of_philo > PHILO_NUM
		|| table->time_to_die <= 0 || table->time_to_die <= 60
		|| table->time_to_eat <= 0 || table->time_to_eat <= 60
		|| table->time_to_sleep <= 0 || table->time_to_sleep <= 60
		|| (table->last_arg_flag && (table->number_of_time_must_eat < 0)))
		return (0);
	return (1);
}

int	init_struct(int ac, char **argv, t_table **table)
{
	*table = malloc(sizeof(t_table));
	if (!(*table))
		return (0);
	(*table)->num_of_philo = ft_atoi(argv[1]);
	(*table)->time_to_die = ft_atoi(argv[2]);
	(*table)->time_to_eat = ft_atoi(argv[3]);
	(*table)->time_to_sleep = ft_atoi(argv[4]);
	(*table)->last_arg_flag = 0;
	if (ac - 1 == 5)
	{
		(*table)->number_of_time_must_eat = ft_atoi(argv[5]);
		(*table)->last_arg_flag = 1;
	}
	else
		(*table)->number_of_time_must_eat = -1;
	(*table)->forks = malloc(sizeof(pthread_mutex_t) * (*table)->num_of_philo);
	if (!((*table)->forks))
		return (0);
	(*table)->philos = malloc(sizeof(t_philo) * (*table)->num_of_philo);
	if (!((*table)->philos))
		return (0);
	if (!input_checker((*table)))
		return (0);
	return (1);
}
