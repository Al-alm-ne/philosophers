/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   death_check.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alde-alm <alde-alm@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/12 23:50:56 by alde-alm          #+#    #+#             */
/*   Updated: 2025/05/13 00:47:06 by alde-alm         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo_bonus.h"

void	precise_usleep(long duration)
{
	long	start;

	start = time_ms();
	while ((time_ms() - start) < duration)
		usleep(500);
}

void	cleanup(t_rules *rules)
{
	int	i;

	i = 0;
	while (i < rules->nb_philo)
		kill(rules->pids[i++], SIGTERM);
	sem_close(rules->sem_forks);
	sem_close(rules->sem_death);
	sem_close(rules->sem_lock);
	sem_unlink("/sem_forks");
	sem_unlink("/sem_death");
	sem_unlink("/sem_lock");
	free(rules->pids);
}

void	*death_checker(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	while (1)
	{
		sem_wait(philo->rules->sem_death);
		if (time_ms() - philo->last_meal > philo->rules->time_to_die)
		{
			print_action(philo, RED"died"RST);
			exit(1);
		}
		sem_post(philo->rules->sem_death);
		usleep(1000);
	}
	return (NULL);
}
