/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ldos-sa2 <ldos-sa2@student.42.rio>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/03 18:20:44 by ldos_sa2          #+#    #+#             */
/*   Updated: 2025/11/21 12:45:26 by ldos-sa2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	one_philo(t_table *table)
{
	printf("%ld 1 has taken a fork\n", time_passed(table));
	sleep_f(table->time_to_die, table);
	printf("%ld 1 died\n", time_passed(table));
}

static void	philo_threads(t_table *table)
{
	pthread_t	monitor;
	pthread_t	*ph;
	int			i;

	i = -1;
	init_mutex(table);
	pthread_create(&monitor, NULL, &mon_routine, table);
	ph = (pthread_t *) malloc(sizeof(pthread_t) * table->num_philos);
	if (!ph)
		return ;
	while (++i < table->num_philos)
	{
		if (pthread_create(&ph[i], NULL, &ph_routine, &table->philos[i]) != 0)
			return ;
	}
	i = -1;
	while (++i < table->num_philos)
	{
		if (pthread_join(ph[i], NULL) != 0)
			return ;
	}
	free(ph);
	pthread_join(monitor, NULL);
	destroy_mutex(table);
}

int	main(int ac, char **av)
{
	t_table	*table;

	table = (t_table *) malloc(sizeof(t_table));
	if (!table)
		return (1);
	if (init_main(ac, av, table) == 1)
		return (1);
	if (table->num_philos == 1)
	{
		one_philo(table);
		free_all(table);
		return (1);
	}
	philo_threads(table);
	free_all(table);
}
