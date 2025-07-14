/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aylamiri <aylamiri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/11 17:33:14 by aylamiri          #+#    #+#             */
/*   Updated: 2025/07/14 12:54:34 by aylamiri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "include/philo.h"

void	display_philo_take_fork(t_philo *philo)
{
	long	exact_time;

	exact_time = get_current_time() - philo->table->start_time;
	pthread_mutex_lock(&philo->table->write_lock);
	printf(YELLOW"%ld %d Philo has taken a fork\n"RESET, exact_time, philo->id);
	pthread_mutex_unlock(&philo->table->write_lock);
}

void	display_philo_eat(t_philo *philo)
{
	long	exact_time;

	exact_time = get_current_time() - philo->table->start_time;
	pthread_mutex_lock(&philo->table->write_lock);
	printf(MAGENTA"%ld %d is eating\n"RESET, exact_time, philo->id);
	pthread_mutex_unlock(&philo->table->write_lock);
}

void	display_sleep_routine(t_philo *philo)
{
	long	exact_time;

	exact_time = get_current_time() - philo->table->start_time;
	pthread_mutex_lock(&philo->table->write_lock);
	printf(CYAN"%ld %d is sleeping\n"RESET, exact_time, philo->id);
	pthread_mutex_unlock(&philo->table->write_lock);
}

void	display_thinking_routine(t_philo *philo)
{
	long	exact_time;

	exact_time = get_current_time() - philo->table->start_time;
	pthread_mutex_lock(&philo->table->write_lock);
	printf(BLUE"%ld %d is thinking\n"RESET, exact_time, philo->id);
	pthread_mutex_unlock(&philo->table->write_lock);
}

void	display_death_status(t_table *table, int i)
{
	pthread_mutex_lock(&table->write_lock);
	printf(RED"%ld %d died\n"RESET,
		get_current_time() - table->start_time,
		table->philos[i].id);
}
