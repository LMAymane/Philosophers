/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   helper_functions.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aylamiri <aylamiri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/14 11:34:52 by aylamiri          #+#    #+#             */
/*   Updated: 2025/07/14 12:58:34 by aylamiri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "include/philo.h"

void	pickup_forks(t_philo *philo)
{
	pthread_mutex_lock(philo->left_fork);
	display_philo_take_fork(philo);
	pthread_mutex_lock(philo->right_fork);
	display_philo_take_fork(philo);
	display_philo_eat(philo);
}

void	unlock_forks_mutexes(t_philo *philo)
{
	pthread_mutex_unlock(philo->left_fork);
	pthread_mutex_unlock(philo->right_fork);
}
