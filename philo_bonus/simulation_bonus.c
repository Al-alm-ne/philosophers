/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simulation_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alde-alm <alde-alm@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/12 22:44:33 by alde-alm          #+#    #+#             */
/*   Updated: 2025/05/13 00:47:50 by alde-alm         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo_bonus.h"

void	print_action(t_philo *philo, char *msg)
{
	long	time;

	time = time_ms() - philo->rules->start_time;
	printf("%ld %d %s\n", time, philo->id, msg);
}

static void	forks_and_eat(t_philo *philo)
{
	sem_wait(philo->rules->sem_lock);
	sem_wait(philo->rules->sem_forks);
	print_action(philo, "has taken a fork");
	sem_wait(philo->rules->sem_forks);
	print_action(philo, "has taken a fork");
	sem_post(philo->rules->sem_lock);
	sem_wait(philo->rules->sem_death);
	print_action(philo, "is eating");
	philo->last_meal = time_ms();
	sem_post(philo->rules->sem_death);
	precise_usleep(philo->rules->time_to_eat);
	philo->meals_eaten++;
	sem_post(philo->rules->sem_forks);
	sem_post(philo->rules->sem_forks);
}

static void	*routine(void *arg)
{
	t_philo		*philo;
	pthread_t	monitor;

	philo = (t_philo *)arg;
	pthread_create(&monitor, NULL, death_checker, philo);
	pthread_detach(monitor);
	if (philo->id % 2 == 0)
		usleep(1000);
	while (1)
	{
		forks_and_eat(philo);
		if (philo->rules->nb_meals > 0
			&& philo->meals_eaten >= philo->rules->nb_meals)
			exit(0);
		print_action(philo, "is sleeping");
		precise_usleep(philo->rules->time_to_sleep);
		print_action(philo, "is thinking");
	}
	return (NULL);
}

void	start_simulation(t_rules *rules)
{
	int		i;
	int		status;
	t_philo	philo;

	i = -1;
	while (++i < rules->nb_philo)
	{
		rules->pids[i] = fork();
		if (rules->pids[i] == 0)
		{
			philo.id = i + 1;
			philo.meals_eaten = 0;
			philo.last_meal = time_ms();
			philo.rules = rules;
			routine(&philo);
		}
	}
	i = -1;
	while (++i < rules->nb_philo)
	{
		waitpid(-1, &status, 0);
		if (WIFEXITED(status) && WEXITSTATUS(status) == 1)
			break ;
	}
}
