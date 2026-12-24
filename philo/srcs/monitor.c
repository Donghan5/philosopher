/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: donghank <donghank@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/24 13:25:14 by donghank          #+#    #+#             */
/*   Updated: 2026/12/24 13:25:14 by donghank         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/*
	Ends the simulation if this philosopher starved.
	The caller holds the state mutex, so nothing can be printed after the death.
*/
static void	check_death(t_table *table, t_philo *philo)
{
	long long	now;

	now = get_time();
	if (now - philo->last_meal_time < table->time_to_die)
		return ;
	table->is_over = 1;
	printf("%lld %d died\n", now - table->start_time, philo->id);
}

/*
	Checks every philosopher until one dies or all of them have eaten enough.
*/
void	monitor(t_table *table, t_philo *philos)
{
	int	fed_count;
	int	i;

	while (!is_over(table))
	{
		pthread_mutex_lock(&table->state);
		fed_count = 0;
		i = 0;
		while (i < table->philo_count && !table->is_over)
		{
			check_death(table, &philos[i]);
			if (philos[i].meal_count >= table->meals_required)
				fed_count++;
			i++;
		}
		if (table->meals_required > 0 && fed_count == table->philo_count)
			table->is_over = 1;
		pthread_mutex_unlock(&table->state);
		usleep(500);
	}
}
