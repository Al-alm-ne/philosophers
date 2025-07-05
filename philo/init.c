/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alde-alm <alde-alm@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/12 18:43:37 by alde-alm          #+#    #+#             */
/*   Updated: 2025/05/13 00:24:14 by alde-alm         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	validate_args(const char *av)
{
	if (!valid_input(av) || (ft_strlen(av) > 10))
		error_exit("Args Error");
	return (ft_atoi(av));
}

long	time_ms(void)
{
	struct timeval	tv;

	if (gettimeofday(&tv, NULL))
		return (0);
	return ((tv.tv_sec * 1000) + (tv.tv_usec / 1000));
}

void	init_rules(t_rules *rules, int ac, char **av)
{
	rules->nb_philos = validate_args(av[1]);
	rules->time_to_die = validate_args(av[2]);
	rules->time_to_eat = validate_args(av[3]);
	rules->time_to_sleep = validate_args(av[4]);
	if (ac == 6)
		rules->nb_meals = validate_args(av[5]);
	else
		rules->nb_meals = -1;
	rules->dead = 0;
	rules->all_ate = 0;
	rules->time_start = time_ms();
}

void	init_mutexes(t_rules *rules)
{
	int	i;

	i = -1;
	rules->forks = malloc(rules->nb_philos * sizeof(pthread_mutex_t));
	if (!rules->forks)
		error_exit("Malloc Error!");
	while (++i < rules->nb_philos)
		pthread_mutex_init(&rules->forks[i], NULL);
	pthread_mutex_init(&rules->print, NULL);
	pthread_mutex_init(&rules->death, NULL);
}

void	init_philos(t_rules *rules)
{
	int	i;

	i = -1;
	rules->philos = malloc(rules->nb_philos * sizeof(t_philo));
	if (!rules->philos)
		error_exit("Malloc Error!");
	while (++i < rules->nb_philos)
	{
		rules->philos[i].id = i + 1;
		rules->philos[i].meals_eaten = 0;
		rules->philos[i].last_meal = rules->time_start;
		rules->philos[i].f_left = i;
		rules->philos[i].f_right = (i + 1) % rules->nb_philos;
		rules->philos[i].rules = rules;
	}
}
