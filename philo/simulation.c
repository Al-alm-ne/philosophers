/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simulation.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alde-alm <alde-alm@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/12 22:44:33 by alde-alm          #+#    #+#             */
/*   Updated: 2025/05/13 00:47:50 by alde-alm         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	philo_print(t_philo *philo, char *msg);

static void	*only_one(t_rules *rules)
{
	t_philo	*philo;

	philo = &rules->philos[0];
	pthread_mutex_lock(&rules->forks[philo->f_left]);
	philo_print(philo, "has taken a fork");
	precise_usleep(rules->time_to_die, rules);
	pthread_mutex_lock(&rules->death);
	rules->dead = 1;
	pthread_mutex_unlock(&rules->death);
	pthread_mutex_lock(&rules->print);
	printf(RED"%ld %d died\n"RST,
		time_ms() - rules->time_start, philo->id);
	pthread_mutex_unlock(&rules->print);
	pthread_mutex_unlock(&rules->forks[philo->f_left]);
	return (NULL);
}

static void	philo_print(t_philo *philo, char *msg)
{
	pthread_mutex_lock(&philo->rules->print);
	if (!philo->rules->dead)
		printf("%ld %d %s\n", time_ms() - philo->rules->time_start,
			philo->id, msg);
	pthread_mutex_unlock(&philo->rules->print);
}

static void	philo_routine(t_philo *philo)
{
	if (philo->id % 2 == 0)
	{
		pthread_mutex_lock(&philo->rules->forks[philo->f_right]);
		philo_print(philo, "has taken a fork");
		pthread_mutex_lock(&philo->rules->forks[philo->f_left]);
		philo_print(philo, "has taken a fork");
	}
	else
	{
		pthread_mutex_lock(&philo->rules->forks[philo->f_left]);
		philo_print(philo, "has taken a fork");
		pthread_mutex_lock(&philo->rules->forks[philo->f_right]);
		philo_print(philo, "has taken a fork");
	}
	pthread_mutex_lock(&philo->rules->death);
	philo->last_meal = time_ms();
	philo->meals_eaten++;
	philo_print(philo, "is eating");
	pthread_mutex_unlock(&philo->rules->death);
	precise_usleep(philo->rules->time_to_eat, philo->rules);
	pthread_mutex_unlock(&philo->rules->forks[philo->f_left]);
	pthread_mutex_unlock(&philo->rules->forks[philo->f_right]);
	philo_print(philo, "is sleeping");
	precise_usleep(philo->rules->time_to_sleep, philo->rules);
	philo_print(philo, "is thinking");
}

static void	*simulation(void *av)
{
	t_philo	*philo;

	philo = (t_philo *)av;
	if (philo->id % 2 == 0)
		usleep(50);
	while (!philo->rules->dead)
		philo_routine(philo);
	return (NULL);
}

void	start_simulation(t_rules *rules)
{
	int			i;
	pthread_t	check;

	if (rules->nb_philos == 1)
		only_one(rules);
	i = -1;
	while (++i < rules->nb_philos)
	{
		if (pthread_create(&rules->philos[i].thread_id, NULL,
				simulation, &rules->philos[i]))
			error_exit("Failed to create thread");
	}
	if (pthread_create(&check, NULL, monitor_death, rules))
		error_exit("Failed to create monitor thread");
	i = -1;
	while (++i < rules->nb_philos)
		pthread_join(rules->philos[i].thread_id, NULL);
	pthread_join(check, NULL);
}
