/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: donghank <donghank@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/31 17:09:02 by donghank          #+#    #+#             */
/*   Updated: 2026/12/24 13:25:14 by donghank         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <limits.h>
# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/time.h>
# include <unistd.h>

/*
	Shared by every thread.
	The state mutex protects is_over, the meals of every philosopher and the
	output, so a death is always the last line printed.
*/
typedef struct s_table
{
	int				philo_count;
	int				time_to_die;
	int				time_to_eat;
	int				time_to_sleep;
	int				meals_required;
	long long		start_time;
	int				is_over;
	pthread_mutex_t	state;
	pthread_mutex_t	*forks;
}	t_table;

/*
	first_fork always has the lower index: with one global order for taking
	forks, the philosophers can never wait for each other in a circle.
*/
typedef struct s_philo
{
	t_table			*table;
	pthread_t		thread;
	int				id;
	pthread_mutex_t	*first_fork;
	pthread_mutex_t	*second_fork;
	long long		last_meal_time;
	int				meal_count;
}	t_philo;

/* init.c */
int			parse_args(t_table *table, int argc, char **argv);
int			init_table(t_table *table);
t_philo		*create_philos(t_table *table);
void		destroy_table(t_table *table, int fork_count);

/* philo.c */
void		*philo_routine(void *arg);

/* monitor.c */
void		monitor(t_table *table, t_philo *philos);

/* utils.c */
long long	get_time(void);
int			is_over(t_table *table);
void		end_simulation(t_table *table);
void		wait_ms(t_table *table, long long duration);
void		print_status(t_philo *philo, char *status);

#endif
