/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aylamiri <aylamiri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/14 12:43:36 by aylamiri          #+#    #+#             */
/*   Updated: 2025/07/14 12:56:46 by aylamiri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "include/philo.h"

int	check_death_state(t_table *table, int *i)
{
	int	t_t_d;

	t_t_d = table->time_to_die;
	if ((get_current_time() - table->philos[*i].last_meal_time) > t_t_d
		&& table->philos[*i].meals_eaten != table->number_of_time_must_eat)
	{
		display_death_status(table, *i);
		pthread_mutex_unlock(&table->last_eating_time_lock);
		return (0);
	}
	return (1);
}

void	monitor(t_table **table)
{
	int		i;
	t_table	*tmp;

	i = 0;
	tmp = (*table);
	while (1337)
	{
		if (i == tmp->num_of_philo)
			i = 0;
		pthread_mutex_lock(&tmp->last_eating_time_lock);
		if (tmp->to_eat <= 0)
		{
			pthread_mutex_unlock(&tmp->last_eating_time_lock);
			return ;
		}
		if (!check_death_state(tmp, &i))
			return ;
		pthread_mutex_unlock(&tmp->last_eating_time_lock);
		i++;
	}
}
