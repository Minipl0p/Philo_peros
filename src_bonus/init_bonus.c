/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_bonus_cop.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miniplop <miniplop@42angouleme.fr>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/26 16:15:55 by miniplop          #+#    #+#             */
/*   Updated: 2025/12/28 19:03:00 by miniplop         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header/philo_bonus.h"

static int	init_semaphores(t_rules *rules)
{
	sem_unlink("/forks");
	sem_unlink("/print");
	sem_unlink("/eat");
	rules->forks = sem_open("/forks", O_CREAT, 0644, rules->nb_philo);
	if (rules->forks == SEM_FAILED)
		return (0);
	rules->print = sem_open("/print", O_CREAT, 0644, 1);
	if (rules->print == SEM_FAILED)
		return (0);
	rules->eat_sem = sem_open("/eat", O_CREAT, 0644, 0);
	if (rules->eat_sem == SEM_FAILED)
		return (0);
	return (1);
}

int	init_rules(int ac, char **av, t_rules *rules)
{
	rules->nb_philo = philo_atol(av[1]);
	rules->die = philo_atol(av[2]);
	rules->eat = philo_atol(av[3]);
	rules->sleep = philo_atol(av[4]);
	rules->must_eat = -1;
	if (ac == 6)
		rules->must_eat = philo_atol(av[5]);
	rules->start_time = gettime();
	rules->pids = ft_calloc(rules->nb_philo, sizeof(pid_t));
	if (!rules->pids)
		return (0);
	if (!init_semaphores(rules))
	{
		if (rules->pids)
			free(rules->pids);
		return (0);
	}
	return (1);
}
