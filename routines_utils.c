/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routines_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ldos_sa2 <ldos-sa2@student.42.rio>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/21 04:49:37 by ldos_sa2          #+#    #+#             */
/*   Updated: 2025/11/21 05:57:50 by ldos_sa2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	print_mutex(t_philo *ph, char *msg)
{
	pthread_mutex_lock(&ph->table->stop);
	if (ph->table->signal == 1)
	{
		pthread_mutex_unlock(&ph->table->stop);
		return ;
	}
	pthread_mutex_lock(&ph->table->print);
	printf("%ld %d %s\n", time_passed(ph->table), ph->id_philo, msg);
	pthread_mutex_unlock(&ph->table->print);
	pthread_mutex_unlock(&ph->table->stop);
}

static void	check_death(t_philo *philo)
{
	pthread_mutex_lock(&philo->table->stop);
	if (philo->table->signal == 1)
	{
		pthread_mutex_unlock(&philo->table->stop);
		return ;
	}
	philo->table->signal = 1;
	pthread_mutex_unlock(&philo->table->stop);
	pthread_mutex_lock(&philo->table->print);
	printf("%ld %d died\n", time_passed(philo->table), philo->id_philo);
	pthread_mutex_unlock(&philo->table->print);
}

void	check_ate(t_table *t)
{
	int	i;
	long	time;

	i = 0;
	while (i <= t->num_philos - 1)
	{
		pthread_mutex_lock(&t->eaten);
		time = time_passed(t) - t->philos[i].last_time_ate;
		pthread_mutex_unlock(&t->eaten);
		if (time > t->time_to_die)
		{
			check_death(&t->philos[i]);
			return ;
		}
		i++;
		}
}
