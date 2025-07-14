/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aylamiri <aylamiri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/14 09:39:09 by aylamiri          #+#    #+#             */
/*   Updated: 2025/07/14 12:58:58 by aylamiri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "include/philo.h"

void	detach_threads(t_table **table, int nmr_philos)
{
	int	i;

	i = 0;
	while (i < nmr_philos)
	{
		pthread_detach((*table)->philos[i].philo);
		i++;
	}
}

static void	ft_destroy_mutexes(t_table **table)
{
	int	i;

	i = 0;
	while ((*table) && i < (*table)->num_of_philo)
	{
		pthread_mutex_destroy(&(*table)->forks[i]);
		i++;
	}
	pthread_mutex_destroy(&(*table)->last_eating_time_lock);
}

static void	memory_cleaning(t_table **table)
{
	t_table	*tmp;

	tmp = (*table);
	if (tmp && tmp->philos)
	{
		free(tmp->philos);
		tmp->philos = NULL;
	}
	if (tmp && tmp->forks)
	{
		free(tmp->forks);
		tmp->forks = NULL;
	}
	if (tmp)
	{
		free(tmp);
		tmp = NULL;
	}
}

void	ft_cleaning(t_table **table)
{
	ft_destroy_mutexes(table);
	memory_cleaning(table);
}
