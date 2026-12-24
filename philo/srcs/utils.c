/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: donghank <donghank@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/31 17:07:17 by donghank          #+#    #+#             */
/*   Updated: 2026/12/24 13:25:14 by donghank         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

long long	get_time(void)
{
	struct timeval	now;

	gettimeofday(&now, NULL);
	return (now.tv_sec * 1000LL + now.tv_usec / 1000);
}

int	is_over(t_table *table)
{
	int	over;

	pthread_mutex_lock(&table->state);
	over = table->is_over;
	pthread_mutex_unlock(&table->state);
	return (over);
}

void	end_simulation(t_table *table)
{
	pthread_mutex_lock(&table->state);
	table->is_over = 1;
	pthread_mutex_unlock(&table->state);
}

// sleeps in short steps, to stop as soon as the simulation is over
void	wait_ms(t_table *table, long long duration)
{
	long long	end;

	end = get_time() + duration;
	while (get_time() < end && !is_over(table))
		usleep(200);
}

void	print_status(t_philo *philo, char *status)
{
	t_table	*table;

	table = philo->table;
	pthread_mutex_lock(&table->state);
	if (!table->is_over)
		printf("%lld %d %s\n", get_time() - table->start_time,
			philo->id, status);
	pthread_mutex_unlock(&table->state);
}
