/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ldos-sa2 <ldos-sa2@student.42.rio>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/19 05:37:23 by ldos_sa2          #+#    #+#             */
/*   Updated: 2025/11/21 12:20:05 by ldos-sa2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

long	gettimestamp(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return ((tv.tv_sec * 1000) + (tv.tv_usec / 1000));
}

long	time_passed(t_table *table)
{
	return ((gettimestamp() - table->start));
}

void	sleep_f(long time_sleep, t_table *table)
{
	long	start;

	start = gettimestamp();
	while ((gettimestamp() - start) < time_sleep)
	{
		if (table->signal == 1)
			return ;
		usleep(100);
	}
}
