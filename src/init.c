/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miniplop <miniplop@42angouleme.fr>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/26 16:15:55 by miniplop          #+#    #+#             */
/*   Updated: 2025/12/27 09:46:27 by miniplop         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header/philo.h"

static void	clean_error(t_rules *rules, t_philos **philos, int mutex_state)
{
	destroy_forks(rules);
	if (mutex_state >= 1)
		pthread_mutex_destroy(&(rules->screen));
	if (mutex_state == 2)
		pthread_mutex_destroy(&(rules->state));
	free_array((void **)philos, rules->nb_philo);
	free(rules->forks);
	free(rules->is_fork_mutexed);
	free(rules);
}

static int	init_philosophers(t_philos **philos, int nb_philo)
{
	int	i;

	i = 0;
	while (i < nb_philo)
	{
		philos[i] = malloc(sizeof(t_philos));
		if (!philos[i])
			return (0);
		philos[i]->name = i + 1;
		philos[i]->last_meal = 0;
		philos[i]->nb_meal = 0;
		philos[i]->rules = NULL;
		i++;
	}
	return (1);
}

static int	init_rules_const(char **av, int ac, t_rules *rules)
{
	rules->nb_philo = (int)philo_atol(av[1]);
	rules->die = philo_atol(av[2]);
	rules->eat = philo_atol(av[3]);
	rules->sleep = philo_atol(av[4]);
	rules->must_eat = -1;
	if (ac == 6)
		rules->must_eat = philo_atol(av[5]);
	rules->is_finish = 0;
	rules->start_time = gettime();
	rules->is_fork_mutexed = ft_calloc(rules->nb_philo, sizeof(int));
	if (!rules->is_fork_mutexed)
		return (0);
	rules->forks = ft_calloc(rules->nb_philo, sizeof(pthread_mutex_t));
	if (!rules->forks)
	{
		free(rules->is_fork_mutexed);
		return (0);
	}
	return (1);
}

static int	init_rules_var(t_rules *rules, t_philos **philos)
{
	int	i;

	i = 0;
	while (i < rules->nb_philo)
	{
		philos[i]->rules = rules;
		if (pthread_mutex_init(&(rules->forks[i]), NULL) != 0)
			return (0);
		rules->is_fork_mutexed[i] = 1;
		i++;
	}
	if (pthread_mutex_init(&(rules->screen), NULL) != 0)
		return (0);
	if (pthread_mutex_init(&(rules->state), NULL) != 0)
		return (0);
	return (1);
}

int	init(int ac, char **av, t_rules *rules, t_philos **philos)
{
	if (!init_rules_const(av, ac, rules))
	{
		free(rules);
		return (0);
	}
	if (!init_philosophers(philos, rules->nb_philo))
	{
		free(rules->forks);
		free(rules->is_fork_mutexed);
		free(rules);
		return (0);
	}
	if (!init_rules_var(rules, philos))
	{
		clean_error(rules, philos, 0);
		return (0);
	}
	return (1);
}
