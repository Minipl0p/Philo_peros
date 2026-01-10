/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pchazalm <pchazalm@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/26 14:46:01 by miniplop          #+#    #+#             */
/*   Updated: 2026/01/10 10:45:49 by pchazalm         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header/philo.h"

static void	join_threads(t_philos **philos, t_rules *rules)
{
	int	i;

	i = 0;
	while (i < rules->nb_philo)
	{
		pthread_join(philos[i]->thread, NULL);
		i++;
	}
}

static void	destroy_all(t_rules *rules, t_philos **philos)
{
	int	i;

	i = 0;
	free_array((void **)philos, rules->nb_philo);
	while (i < rules->nb_philo)
	{
		if (rules->is_fork_mutexed[i] == 1)
			pthread_mutex_destroy(&(rules->forks[i]));
		i++;
	}
	free(rules->forks);
	free(rules->is_fork_mutexed);
	pthread_mutex_destroy(&(rules->screen));
	pthread_mutex_destroy(&(rules->state));
	free(rules);
}

static void	set_finish(t_rules *rules)
{
	pthread_mutex_lock(&(rules->state));
	rules->is_finish = 1;
	pthread_mutex_unlock(&(rules->state));
}

static int	start_threads(t_philos **philos, t_rules *rules)
{
	int	i;
	int	check;

	i = 0;
	while (i < rules->nb_philo)
	{
		check = pthread_create(&(philos[i]->thread), NULL, routine, philos[i]);
		if (check != 0)
			return (0);
		i += 2;
	}
	usleep(50);
	i = 1;
	while (i < rules->nb_philo)
	{
		check = pthread_create(&(philos[i]->thread), NULL, routine, philos[i]);
		if (check != 0)
			return (0);
		i += 2;
	}
	return (1);
}

int	main(int ac, char **av)
{
	t_rules		*rules;
	t_philos	**philos;
	pthread_t	monitor_thread;

	if (philo_pars(ac, av) == 0)
		return (1);
	rules = malloc(sizeof(t_rules));
	if (!rules)
		return (1);
	philos = malloc(sizeof(t_philos *) * (philo_atol(av[1]) + 1));
	if (!philos)
	{
		free(rules);
		return (1);
	}
	philos[philo_atol(av[1])] = NULL;
	if (init(ac, av, rules, philos) == 0)
		return (1);
	if (start_threads(philos, rules) == 0)
		set_finish(rules);
	pthread_create(&monitor_thread, NULL, monitor, philos);
	pthread_join(monitor_thread, NULL);
	join_threads(philos, rules);
	destroy_all(rules, philos);
	return (0);
}
