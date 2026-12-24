/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: donghank <donghank@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/31 17:07:30 by donghank          #+#    #+#             */
/*   Updated: 2026/12/24 13:25:14 by donghank         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	eat(t_philo *philo)
{
	t_table	*table;

	table = philo->table;
	pthread_mutex_lock(philo->first_fork);
	print_status(philo, "has taken a fork");
	pthread_mutex_lock(philo->second_fork);
	print_status(philo, "has taken a fork");
	pthread_mutex_lock(&table->state);
	philo->last_meal_time = get_time();
	pthread_mutex_unlock(&table->state);
	print_status(philo, "is eating");
	wait_ms(table, table->time_to_eat);
	pthread_mutex_lock(&table->state);
	philo->meal_count++;
	pthread_mutex_unlock(&table->state);
	pthread_mutex_unlock(philo->second_fork);
	pthread_mutex_unlock(philo->first_fork);
}

/*
	With an odd number of philosophers, one of them has to let two neighbours
	eat first. Thinking for that long gives everyone a turn.
*/
static void	think(t_philo *philo)
{
	t_table		*table;
	long long	duration;

	table = philo->table;
	print_status(philo, "is thinking");
	duration = 2LL * table->time_to_eat - table->time_to_sleep;
	if (table->philo_count % 2 == 1 && duration > 0)
		wait_ms(table, duration);
}

static void	wait_alone(t_philo *philo)
{
	pthread_mutex_lock(philo->first_fork);
	print_status(philo, "has taken a fork");
	while (!is_over(philo->table))
		usleep(500);
	pthread_mutex_unlock(philo->first_fork);
}

void	*philo_routine(void *arg)
{
	t_philo	*philo;
	t_table	*table;

	philo = arg;
	table = philo->table;
	if (table->philo_count == 1)
		return (wait_alone(philo), NULL);
	if (philo->id % 2 == 0)
		wait_ms(table, table->time_to_eat / 2);
	while (!is_over(table))
	{
		eat(philo);
		print_status(philo, "is sleeping");
		wait_ms(table, table->time_to_sleep);
		think(philo);
	}
	return (NULL);
}
