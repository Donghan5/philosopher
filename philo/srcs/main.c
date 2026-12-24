/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: donghank <donghank@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/31 17:07:23 by donghank          #+#    #+#             */
/*   Updated: 2026/12/24 13:25:14 by donghank         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/*
	Starts one thread per philosopher, then watches them until the simulation
	is over. If a thread cannot be created, the ones already running stop.
*/
static int	run_simulation(t_table *table, t_philo *philos)
{
	int	started;
	int	i;

	table->start_time = get_time();
	i = 0;
	while (i < table->philo_count)
		philos[i++].last_meal_time = table->start_time;
	started = 0;
	while (started < table->philo_count
		&& !pthread_create(&philos[started].thread, NULL, philo_routine,
			&philos[started]))
		started++;
	if (started == table->philo_count)
		monitor(table, philos);
	else
		end_simulation(table);
	i = 0;
	while (i < started)
		pthread_join(philos[i++].thread, NULL);
	return (started == table->philo_count);
}

int	main(int argc, char **argv)
{
	t_table	table;
	t_philo	*philos;
	int		success;

	if ((argc != 5 && argc != 6) || !parse_args(&table, argc, argv))
	{
		printf("Usage: %s number_of_philosophers time_to_die time_to_eat "
			"time_to_sleep [number_of_meals]\n", argv[0]);
		return (1);
	}
	if (!init_table(&table))
		return (printf("Error: cannot create the forks\n"), 1);
	philos = create_philos(&table);
	success = philos && run_simulation(&table, philos);
	if (!success)
		printf("Error: cannot create the philosophers\n");
	free(philos);
	destroy_table(&table, table.philo_count);
	return (!success);
}
