/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aylamiri <aylamiri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/11 17:35:53 by aylamiri          #+#    #+#             */
/*   Updated: 2025/07/14 12:53:04 by aylamiri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "include/philo.h"

void	update_philo_state(t_philo **philo)
{
	pthread_mutex_lock(&(*philo)->table->last_eating_time_lock);
	(*philo)->last_meal_time = get_current_time();
	(*philo)->meals_eaten++;
	pthread_mutex_unlock(&(*philo)->table->last_eating_time_lock);
}

int	check_eating_state(t_philo **philo)
{
	if ((*philo)->meals_eaten == (*philo)->table->number_of_time_must_eat)
	{
		pthread_mutex_lock(&(*philo)->table->last_eating_time_lock);
		(*philo)->table->to_eat--;
		pthread_mutex_unlock(&(*philo)->table->last_eating_time_lock);
		return (0);
	}
	return (1);
}

void	*philo_routine(void *data)
{
	t_philo	*philo;

	philo = (t_philo *)data;
	if (philo->table->number_of_time_must_eat == 0)
		return (NULL);
	if (philo->id % 2 == 0)
		usleep(200);
	while (1337)
	{
		pickup_forks(philo);
		update_philo_state(&philo);
		ft_usleep(philo->table->time_to_eat);
		unlock_forks_mutexes(philo);
		if (!check_eating_state(&philo))
			break ;
		display_sleep_routine(philo);
		ft_usleep(philo->table->time_to_sleep);
		display_thinking_routine(philo);
	}
	return (NULL);
}

int	start_philo_simulation(t_table **table)
{
	t_table	*tmp;
	int		i;

	i = 0;
	tmp = (*table);
	tmp->start_time = get_current_time();
	if (tmp->number_of_time_must_eat == 0)
		tmp->to_eat = 0;
	else
		tmp->to_eat = tmp->num_of_philo;
	if (!init_mutexes(tmp))
		return (ft_error_display("Init mutexes failed !"), 0);
	ft_fill_philos_data(table);
	while (i < tmp->num_of_philo)
	{
		if (pthread_create(&tmp->philos[i].philo, NULL,
				philo_routine, &tmp->philos[i]) != 0)
			return (ft_error_display("thread creation failed !"), 0);
		i++;
	}
	monitor(table);
	detach_threads(table, tmp->num_of_philo);
	return (1);
}
