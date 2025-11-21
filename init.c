/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ldos-sa2 <ldos-sa2@student.42.rio>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/03 18:21:00 by ldos_sa2          #+#    #+#             */
/*   Updated: 2025/11/21 09:32:10 by ldos-sa2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	validate_input(int ac, char **av)
{
	int	i;

	i = 1;
	if (ac <= 4 || ac > 6)
	{
		printf("Wrong number of args. Ex: ./philo <n_philos> <time_to_die>");
		printf(" <time_to_eat> <time_to_sleep> <opt:num_of_meals>\n");
		return (1);
	}
	while (i < 5)
	{
		if (ft_isd(av[i]) == 0 || ft_atol(av[i]) <= 0 || ft_atol(av[i]) >= 5000)
		{
			printf("Invalid input\n");
			return (1);
		}
		i++;
	}
	if (ac == 6 && (ft_isd(av[5]) == 0 || ft_atol(av[5]) >= 5000))
	{
		printf("Invalid input\n");
		return (1);
	}
	return (0);
}

static void	init_table(int ac, char **av, t_table *table)
{
	if (!table)
		return ;
	table->num_philos = ft_atol(av[1]);
	table->time_to_die = ft_atol(av[2]);
	table->time_to_eat = ft_atol(av[3]);
	table->time_to_sleep = ft_atol(av[4]);
	table->signal = 0;
	if (ac == 6)
		table->max_meals = (ft_atol(av[5]));
	else
		table->max_meals = -1;
	table->fulls = 0;
	table->start = gettimestamp();
}

t_philo	*init_philos(t_table *table)
{
	t_philo	*philos;
	long	n_philos;
	long	i;

	i = 0;
	n_philos = table->num_philos;
	philos = (t_philo *) malloc(sizeof(t_philo) * n_philos);
	if (!philos)
		return (NULL);
	while (i < n_philos)
	{
		philos[i].id_philo = i + 1;
		philos[i].l_fork = (i + 1) % n_philos;
		philos[i].r_fork = i;
		philos[i].last_time_ate = table->start;
		philos[i].table = table;
		philos[i].times_ate = 0;
		i++;
	}
	return (philos);
}

t_forks	*init_forks(t_table *table)
{
	t_forks	*forks;
	long	n_forks;
	long	i;

	i = 0;
	n_forks = table->num_philos;
	forks = (t_forks *) malloc(sizeof(t_forks) * n_forks);
	if (!forks)
		return (NULL);
	while (i < n_forks)
	{
		forks[i].id_fork = i;
		i++;
	}
	return (forks);
}

int	init_main(int c, char **v, t_table *table)
{
	if (validate_input(c, v) == 1)
	{
		free_all(table);
		return (1);
	}
	init_table(c, v, table);
	table->philos = init_philos(table);
	table->forks = init_forks(table);
	return (0);
}
