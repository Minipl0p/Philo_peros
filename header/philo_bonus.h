/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_bonus.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miniplop <miniplop@42angouleme.fr>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/26 14:46:32 by miniplop          #+#    #+#             */
/*   Updated: 2026/01/09 18:32:36 by pchazalm         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_BONUS_H
# define PHILO_BONUS_H

# include <pthread.h>
# include <semaphore.h>
# include <fcntl.h>
# include <sys/wait.h>
# include <stdlib.h>
# include <stdio.h>
# include <unistd.h>

typedef struct s_rules
{
	int			nb_philo;
	long		die;
	long		eat;
	long		sleep;
	int			must_eat;
	long		start_time;
	sem_t		*forks;
	sem_t		*print;
	sem_t		*eat_sem;
	pid_t		*pids;
	pthread_t	eat_done;
}				t_rules;

typedef struct s_philo
{
	int		name;
	long	last_meal;
	int		nb_meal;
	t_rules	*rules;
}				t_philo;

// pars
int		philo_pars(int ac, char **av);

// minilib
long	gettime(void);
void	*ft_calloc(size_t nmemb, size_t size);
long	philo_atol(char *str);

// routine
void	*routine(void *arg);

// init
int		init_rules(int ac, char **av, t_rules *rules);

// monitoring
void	philo_process(t_rules *rules, int name);
void	*monitor(void *arg);
void	clean_all(t_rules *rules);

#endif
