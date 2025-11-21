/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routines.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ldos-sa2 <ldos-sa2@student.42.rio>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/21 04:46:47 by ldos_sa2          #+#    #+#             */
/*   Updated: 2025/11/21 12:45:47 by ldos-sa2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	take_forks(t_philo *philo)
{
	if (philo->id_philo % 2 == 0)
	{
		pthread_mutex_lock(&philo->table->forks[philo->r_fork].fork);
		print_mutex(philo, "has taken a fork");
		pthread_mutex_lock(&philo->table->forks[philo->l_fork].fork);
		print_mutex(philo, "has taken a fork");
	}
	else
	{
		pthread_mutex_lock(&philo->table->forks[philo->l_fork].fork);
		print_mutex(philo, "has taken a fork");
		pthread_mutex_lock(&philo->table->forks[philo->r_fork].fork);
		print_mutex(philo, "has taken a fork");
	}
}

static void	eat(t_philo *ph)
{
	take_forks(ph);
	print_mutex(ph, "is eating");
	pthread_mutex_lock(&ph->table->eaten);
	ph->last_time_ate = time_passed(ph->table);
	pthread_mutex_unlock(&ph->table->eaten);
	sleep_f((ph->table->time_to_eat), ph->table);
	pthread_mutex_lock(&ph->table->eaten);
	ph->times_ate++;
	if (ph->table->max_meals != -1 && ph->times_ate == ph->table->max_meals)
	{
		ph->table->fulls++;
		if (ph->table->fulls == ph->table->num_philos)
		{
			pthread_mutex_lock(&ph->table->stop);
			ph->table->signal = 1;
			pthread_mutex_unlock(&ph->table->stop);
		}
	}
	pthread_mutex_unlock(&ph->table->eaten);
	pthread_mutex_unlock(&ph->table->forks[ph->r_fork].fork);
	pthread_mutex_unlock(&ph->table->forks[ph->l_fork].fork);
}

static void	sleep_think(t_philo *ph)
{
	pthread_mutex_lock(&ph->table->stop);
	if (ph->table->signal == 1)
	{
		pthread_mutex_unlock(&ph->table->stop);
		return ;
	}
	pthread_mutex_unlock(&ph->table->stop);
	print_mutex(ph, "is sleeping");
	sleep_f(ph->table->time_to_sleep, ph->table);
}

void	*mon_routine(void *arg)
{
	t_table	*t;

	t = (t_table *)arg;
	while (1)
	{
		pthread_mutex_lock(&t->stop);
		if (t->signal == 1)
		{
			pthread_mutex_unlock(&t->stop);
			return (NULL);
		}
		pthread_mutex_unlock(&t->stop);
		check_ate(t);
		sleep_f(1, t);
	}
	return (NULL);
}

void	*ph_routine(void *arg)
{
	t_philo	*philos;

	philos = (t_philo *)arg;
	while (1)
	{
		pthread_mutex_lock(&philos->table->stop);
		if (philos->table->signal == 1)
		{
			pthread_mutex_unlock(&philos->table->stop);
			return (NULL);
		}
		if (philos->id_philo % 2 == 0)
			usleep(50);
		pthread_mutex_unlock(&philos->table->stop);
		if (philos->table->signal != 1)
		{
			print_mutex(philos, "is thinking");
			eat(philos);
			sleep_think(philos);
		}
	}
	return (NULL);
}
