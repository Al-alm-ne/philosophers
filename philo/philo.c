/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alde-alm <alde-alm@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/12 11:37:26 by alde-alm          #+#    #+#             */
/*   Updated: 2025/05/13 00:30:59 by alde-alm         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	error_exit(const char *msg)
{
	printf(MAGENTA"=== %s ===\n"RST, msg);
	exit(EXIT_FAILURE);
}

int	main(int ac, char **av)
{
	int		i;
	t_rules	rules;

	i = -1;
	if (ac != 5 && ac != 6)
		error_exit("Args Error");
	init_rules(&rules, ac, av);
	init_mutexes(&rules);
	init_philos(&rules);
	start_simulation(&rules);
	pthread_mutex_destroy(&rules.print);
	pthread_mutex_destroy(&rules.death);
	while (++i < rules.nb_philos)
		pthread_mutex_destroy(&rules.forks[i]);
	free(rules.philos);
	free(rules.forks);
	return (0);
}
