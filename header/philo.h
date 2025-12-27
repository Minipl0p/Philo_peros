/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miniplop <miniplop@42angouleme.fr>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/26 14:46:32 by miniplop          #+#    #+#             */
/*   Updated: 2025/12/27 09:46:11 by miniplop         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
#define PHILO_H

# include <pthread.h>
# include <sys/time.h>
# include <stdlib.h>
# include <stdio.h>
# include <unistd.h>

# define LEFT_FORK(p)   ((p)->name - 1)
# define RIGHT_FORK(p)   ((p)->name % (p)->rules->nb_philo)


typedef struct	s_rules
{
	int				nb_philo;
	long			die;
	long			sleep;
	long			eat;
	long			start_time;
	int				must_eat;
	int				is_finish;
	int				name_philo;
	int				*is_fork_mutexed;
	pthread_mutex_t	*forks;
	pthread_mutex_t	screen;
	pthread_mutex_t	state;
}				t_rules;

typedef struct s_philos
{
	int			name;
	int			nb_meal;
	long		last_meal;
	pthread_t	thread;
	t_rules		*rules;
}				t_philos;

// pars
int		philo_pars(int ac, char **av);

// minilib
long	philo_atol(char *str);
void	*ft_calloc(size_t nmemb, size_t size);
void	free_array(void **arr, int size);
long	gettime();
void	destroy_forks(t_rules *rules);

// routine
void	*routine(void *args);

// init
int		init(int ac, char **av, t_rules *rules, t_philos **philos);

// routine
void	*monitor(void *args);

#endif
