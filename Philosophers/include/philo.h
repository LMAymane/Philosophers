/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aylamiri <aylamiri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/30 23:46:06 by aylamiri          #+#    #+#             */
/*   Updated: 2025/07/14 12:46:04 by aylamiri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <unistd.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/time.h>
# include <pthread.h>
# include <limits.h>
# define PHILO_NUM 200
# define EXIT_ERROR 1
# define GREEN  "\033[0;32m"
# define RED    "\033[0;31m"
# define YELLOW "\033[0;33m"
# define BLUE   "\033[0;34m"
# define MAGENTA "\033[0;35m"
# define CYAN   "\033[0;36m"
# define RESET  "\033[0m"

typedef struct s_philo
{
	int				id;
	int				meals_eaten;
	long			last_meal_time;
	pthread_mutex_t	*right_fork;
	pthread_mutex_t	*left_fork;
	pthread_t		philo;
	struct s_table	*table;
}	t_philo;

typedef struct s_table
{
	int				num_of_philo;
	int				time_to_die;
	int				time_to_eat;
	int				time_to_sleep;
	int				number_of_time_must_eat;
	int				last_arg_flag;
	long			start_time;
	int				to_eat;
	int				simulation_stop;
	pthread_mutex_t	*forks;
	pthread_mutex_t	write_lock;
	pthread_mutex_t	last_eating_time_lock;
	t_philo			*philos;
}	t_table;

int		check_input(int ac, char **av);
int		ft_isdigit(int c);
int		ft_atoi(const char *str);
int		init_struct(int ac, char **argv, t_table **table);
int		init_mutexes(t_table *table);
long	get_current_time(void);
void	ft_fill_philos_data(t_table **table);
void	pickup_forks(t_philo *philo);
void	unlock_forks_mutexes(t_philo *philo);
void	display_philo_take_fork(t_philo *philo);
void	display_philo_eat(t_philo *philo);
void	display_sleep_routine(t_philo *philo);
void	display_thinking_routine(t_philo *philo);
void	ft_usleep(int time_value);
int		start_philo_simulation(t_table **table);
void	*philo_routine(void *data);
int		check_eating_state(t_philo **philo);
void	update_philo_state(t_philo **philo);
void	monitor(t_table **table);
void	display_death_status(t_table *table, int i);
void	detach_threads(t_table **table, int nmr_philos);
void	ft_cleaning(t_table **table);
void	ft_error_display(char *error_msg);

#endif