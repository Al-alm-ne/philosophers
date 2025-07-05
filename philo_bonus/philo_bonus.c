/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alde-alm <alde-alm@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/12 11:37:26 by alde-alm          #+#    #+#             */
/*   Updated: 2025/05/13 00:30:59 by alde-alm         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo_bonus.h"

void	error_exit(const char *msg)
{
	printf(MAGENTA"=== %s ===\n"RST, msg);
	exit(EXIT_FAILURE);
}

int	main(int ac, char **av)
{
	t_rules	rules;

	if (ac != 5 && ac != 6)
		error_exit("Args Error");
	init_rules(&rules, ac, av);
	init_semaphores(&rules);
	start_simulation(&rules);
	cleanup(&rules);
	return (0);
}
