/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_mutexes.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aylamiri <aylamiri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/10 00:52:22 by aylamiri          #+#    #+#             */
/*   Updated: 2025/07/14 12:58:15 by aylamiri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "include/philo.h"

long	get_current_time(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000 + tv.tv_usec / 1000);
}

void	ft_fill_philos_data(t_table **table)
{
	int	i;

	i = 0;
	while (i < (*table)->num_of_philo)
	{
		(*table)->philos[i].id = i + 1;
		(*table)->philos[i].meals_eaten = 0;
		(*table)->philos[i].last_meal_time = get_current_time();
		(*table)->philos[i].left_fork = &(*table)->forks[i];
		(*table)->philos[i].table = (*table);
		if (i != (*table)->num_of_philo - 1)
			(*table)->philos[i].right_fork = &(*table)->forks[i + 1];
		else
			(*table)->philos[i].right_fork = &(*table)->forks[0];
		i++;
	}
}

int	init_mutexes(t_table *table)
{
	int	i;

	i = 0;
	if (pthread_mutex_init(&table->write_lock, NULL) != 0)
		return (0);
	if (pthread_mutex_init(&table->last_eating_time_lock, NULL) != 0)
	{
		pthread_mutex_destroy(&table->write_lock);
		return (0);
	}
	while (i < table->num_of_philo)
	{
		if (pthread_mutex_init(&table->forks[i], NULL) != 0)
		{
			pthread_mutex_destroy(&table->write_lock);
			pthread_mutex_destroy(&table->last_eating_time_lock);
			return (0);
		}
		i++;
	}
	return (1);
}
