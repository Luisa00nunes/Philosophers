/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ldos-sa2 <ldos-sa2@student.42.rio>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/03 17:40:20 by ldos_sa2          #+#    #+#             */
/*   Updated: 2025/11/21 11:22:30 by ldos-sa2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <unistd.h>
# include <stdlib.h>
# include <stdio.h>
# include <pthread.h>
# include <sys/time.h>

# define M_I 2147483647

typedef struct s_table	t_table;

typedef struct s_forks
{
	int				id_fork;
	pthread_mutex_t	fork;
}			t_forks;

typedef struct s_philo
{
	int			id_philo;
	int			times_ate;
	long		last_time_ate;
	int			l_fork;
	int			r_fork;
	t_table		*table;
}			t_philo;

typedef struct s_table
{
	long			num_philos;
	long			time_to_die;
	long			time_to_eat;
	long			time_to_sleep;
	long			max_meals;
	long			start;
	int				signal;
	long			fulls;
	pthread_mutex_t	print;
	pthread_mutex_t	eaten;
	pthread_mutex_t	stop;
	t_forks			*forks;
	t_philo			*philos;
}			t_table;

long	ft_atol(const char *nptr);
int		ft_isd(char *c);

int		init_main(int c, char **v, t_table *table);

long	gettimestamp(void);
void	sleep_f(long time_sleep, t_table *table);
long	time_passed(t_table *table);

void	init_mutex(t_table *table);
void	destroy_mutex(t_table *table);

void	print_mutex(t_philo *ph, char *msg);
void	*ph_routine(void *arg);
void	*mon_routine(void *arg);
void	check_ate(t_table *t);
void	check_death(t_philo *philo);

void	free_all(t_table *table);

#endif
