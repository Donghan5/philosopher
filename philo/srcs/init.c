/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: donghank <donghank@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/31 17:07:15 by donghank          #+#    #+#             */
/*   Updated: 2026/12/24 13:25:14 by donghank         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/*
	Returns the value of a string made only of digits, or -1 if it is not one
	or does not fit in an int.
*/
static int	parse_number(char *str)
{
	long long	number;
	int			i;

	number = 0;
	i = 0;
	while (str[i] >= '0' && str[i] <= '9' && number <= INT_MAX)
		number = number * 10 + (str[i++] - '0');
	if (i == 0 || str[i] != '\0' || number > INT_MAX)
		return (-1);
	return (number);
}

int	parse_args(t_table *table, int argc, char **argv)
{
	table->philo_count = parse_number(argv[1]);
	table->time_to_die = parse_number(argv[2]);
	table->time_to_eat = parse_number(argv[3]);
	table->time_to_sleep = parse_number(argv[4]);
	table->meals_required = 0;
	if (argc == 6)
	{
		table->meals_required = parse_number(argv[5]);
		if (table->meals_required <= 0)
			return (0);
	}
	return (table->philo_count > 0 && table->time_to_die >= 0
		&& table->time_to_eat >= 0 && table->time_to_sleep >= 0);
}

void	destroy_table(t_table *table, int fork_count)
{
	while (fork_count > 0)
		pthread_mutex_destroy(&table->forks[--fork_count]);
	free(table->forks);
	pthread_mutex_destroy(&table->state);
}

int	init_table(t_table *table)
{
	int	i;

	table->is_over = 0;
	if (pthread_mutex_init(&table->state, NULL))
		return (0);
	table->forks = malloc(sizeof(pthread_mutex_t) * table->philo_count);
	if (!table->forks)
		return (destroy_table(table, 0), 0);
	i = 0;
	while (i < table->philo_count)
	{
		if (pthread_mutex_init(&table->forks[i], NULL))
			return (destroy_table(table, i), 0);
		i++;
	}
	return (1);
}

t_philo	*create_philos(t_table *table)
{
	t_philo	*philos;
	int		right;
	int		i;

	philos = malloc(sizeof(t_philo) * table->philo_count);
	if (!philos)
		return (NULL);
	memset(philos, 0, sizeof(t_philo) * table->philo_count);
	i = 0;
	while (i < table->philo_count)
	{
		right = (i + 1) % table->philo_count;
		philos[i].table = table;
		philos[i].id = i + 1;
		philos[i].first_fork = &table->forks[i];
		philos[i].second_fork = &table->forks[right];
		if (right < i)
		{
			philos[i].first_fork = &table->forks[right];
			philos[i].second_fork = &table->forks[i];
		}
		i++;
	}
	return (philos);
}
