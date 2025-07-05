/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_utils_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alde-alm <alde-alm@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/12 13:27:03 by alde-alm          #+#    #+#             */
/*   Updated: 2025/05/12 19:51:27 by alde-alm         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo_bonus.h"

static int	ft_isdigit(char c)
{
	if (c >= '0' && c <= '9')
		return (1);
	return (0);
}

int	ft_strlen(const char *av)
{
	int	i;

	i = 0;
	while (av[i])
		i++;
	return (i);
}

int	ft_atoi(const char *av)
{
	int		i;
	long	num;

	i = -1;
	num = 0;
	while (av[++i])
	{
		if (!ft_isdigit(av[i]))
			error_exit("Args Error");
	}
	i = 0;
	while (av[i] == 32 || (av[i] >= 9 && av[i] <= 13))
		i++;
	if (av[i] == '+' || av[i] == '-')
	{
		if (av[i] == '-')
			error_exit("Args Error");
		i++;
	}
	while (ft_isdigit(av[i]))
	{
		num = num * 10 + (av[i] - '0');
		i++;
	}
	return ((int)num);
}

bool	valid_input(const char *av)
{
	if (ft_atoi(av) >= 1 && ft_atoi(av) <= INT_MAX)
		return (true);
	return (false);
}
