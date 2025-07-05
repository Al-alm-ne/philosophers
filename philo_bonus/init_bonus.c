/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alde-alm <alde-alm@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/12 18:43:37 by alde-alm          #+#    #+#             */
/*   Updated: 2025/05/13 00:24:14 by alde-alm         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo_bonus.h"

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
	rules->nb_philo = validate_args(av[1]);
	rules->time_to_die = validate_args(av[2]);
	rules->time_to_eat = validate_args(av[3]);
	rules->time_to_sleep = validate_args(av[4]);
	if (ac == 6)
		rules->nb_meals = validate_args(av[5]);
	else
		rules->nb_meals = -1;
	rules->someone_died = 0;
	rules->start_time = time_ms();
	rules->pids = malloc(sizeof(pid_t) * rules->nb_philo);
	if (!rules->pids)
		error_exit("Malloc Error");
}

void	init_semaphores(t_rules *rules)
{
	sem_unlink("/sem_forks");
	sem_unlink("/sem_death");
	sem_unlink("/sem_lock");
	rules->sem_forks = sem_open("/sem_forks",
			O_CREAT | O_EXCL, 0644, rules->nb_philo);
	if (rules->sem_forks == SEM_FAILED)
		error_exit("Failed to open /sem_forks");
	rules->sem_death = sem_open("/sem_death", O_CREAT | O_EXCL, 0644, 1);
	if (rules->sem_death == SEM_FAILED)
		error_exit("Failed to open /sem_death");
	rules->sem_lock = sem_open("/sem_lock", O_CREAT | O_EXCL, 0644, 1);
	if (rules->sem_lock == SEM_FAILED)
		error_exit("Failed to open /sem_lock");
}
