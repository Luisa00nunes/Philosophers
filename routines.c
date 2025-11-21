/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routines.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ldos_sa2 <ldos-sa2@student.42.rio>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/21 04:46:47 by ldos_sa2          #+#    #+#             */
/*   Updated: 2025/11/21 06:39:39 by ldos_sa2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	take_forks(t_philo *philo)
{
	if(philo->id_philo % 2 == 0)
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
	pthread_mutex_lock(&ph->table->eaten);
	ph->last_time_ate = time_passed(ph->table);
	pthread_mutex_unlock(&ph->table->eaten);
	print_mutex(ph, "is eating");
	sleep_f(ph->table->time_to_eat, ph->table);
	pthread_mutex_lock(&ph->table->eaten);
	ph->times_ate++;
	pthread_mutex_unlock(&ph->table->eaten);
	if(ph->table->max_meals != -1 && ph->times_ate == ph->table->max_meals)
	{
		ph->table->fulls++;
		if(ph->table->fulls == ph->table->num_philos)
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
	print_mutex(ph, "is sleeping");
	sleep_f(ph->table->time_to_sleep, ph->table);
	print_mutex(ph, "is thinking");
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
		sleep_f(2, t);
	}
	return (NULL);
}

void	*philos_routine(void *arg)
{
	t_philo *philos = (t_philo *)arg;

	while(1)
	{
		pthread_mutex_lock(&philos->table->stop);
		if (philos->table->signal == 1)
		{
			pthread_mutex_unlock(&philos->table->stop);
			return (NULL);
		}
		pthread_mutex_unlock(&philos->table->stop);
		eat(philos);
		pthread_mutex_unlock(&philos->table->eaten);
		sleep_think(philos);
	}
	return (NULL);
}
