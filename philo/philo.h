/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alde-alm <alde-alm@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/07 14:44:49 by alde-alm          #+#    #+#             */
/*   Updated: 2025/05/13 00:48:48 by alde-alm         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H
# define RST		"\033[0m"
# define RED		"\033[1;31m"
# define GREEN		"\033[1;32m"
# define YELLOW		"\033[1;33m"
# define BLUE		"\033[1;34m"
# define MAGENTA	"\033[1;35m"
# define CYAN		"\033[1;36m"
# define WHITE		"\033[1;37m"

# include <stdlib.h>
# include <unistd.h>
# include <limits.h>
# include <stdio.h>
# include <stdbool.h>
# include <pthread.h>
# include <sys/time.h>

typedef struct s_rules	t_rules;

typedef struct s_philo
{
	int				id;
	int				meals_eaten;
	int				f_left;
	int				f_right;
	long			last_meal;
	pthread_t		thread_id;
	t_rules			*rules;
}					t_philo;

struct	s_rules
{
	int				nb_philos;
	int				time_to_die;
	int				time_to_eat;
	int				time_to_sleep;
	int				nb_meals;
	int				dead;
	int				all_ate;
	long			time_start;
	pthread_mutex_t	*forks;
	pthread_mutex_t	print;
	pthread_mutex_t	death;
	t_philo			*philos;
};

int		ft_strlen(const char *av);
int		ft_atoi(const char *av);
bool	valid_input(const char *av);
long	time_ms(void);
void	error_exit(const char *msg);
void	init_rules(t_rules *rules, int ac, char **av);
void	init_mutexes(t_rules *rules);
void	init_philos(t_rules *rules);
void	start_simulation(t_rules *rules);
void	*monitor_death(void *av);
void	precise_usleep(long duration, t_rules *rules);

#endif
