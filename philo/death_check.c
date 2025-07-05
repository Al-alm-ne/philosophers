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

#include "philo.h"

void	precise_usleep(long duration, t_rules *rules)
{
	long	start;

	start = time_ms();
	while (!rules->dead)
	{
		if ((time_ms() - start) >= duration)
			break ;
		usleep(50);
	}
}

static bool	check_death(t_rules *rules)
{
	int	i;

	i = 0;
	while (i < rules->nb_philos)
	{
		pthread_mutex_lock(&rules->death);
		if ((time_ms() - rules->philos[i].last_meal) > rules->time_to_die)
		{
			rules->dead = 1;
			pthread_mutex_unlock(&rules->death);
			pthread_mutex_lock(&rules->print);
			printf(RED"%ld %d died\n"RST, time_ms() - rules->time_start,
				rules->philos[i].id);
			pthread_mutex_unlock(&rules->print);
			return (true);
		}
		pthread_mutex_unlock(&rules->death);
		i++;
	}
	return (false);
}

static bool	check_all_ate(t_rules *rules)
{
	int	i;
	int	count;

	if (rules->nb_meals <= 0)
		return (false);
	i = 0;
	count = 0;
	while (i < rules->nb_philos)
	{
		pthread_mutex_lock(&rules->death);
		if (rules->philos[i].meals_eaten >= rules->nb_meals)
			count++;
		pthread_mutex_unlock(&rules->death);
		i++;
	}
	if (count == rules->nb_philos)
	{
		rules->dead = 1;
		return (true);
	}
	return (false);
}

void	*monitor_death(void *av)
{
	t_rules	*rules;

	rules = (t_rules *)av;
	while (!rules->dead)
	{
		if (check_death(rules))
			break ;
		if (check_all_ate(rules))
			break ;
		precise_usleep(1, rules);
	}
	return (NULL);
}
