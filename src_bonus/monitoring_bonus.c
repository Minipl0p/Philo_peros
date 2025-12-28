/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitoring_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miniplop <miniplop@42angouleme.fr>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/27 09:38:18 by miniplop          #+#    #+#             */
/*   Updated: 2025/12/28 19:23:38 by miniplop         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header/philo_bonus.h"

void	clean_all(t_rules *rules)
{
	if (!rules)
		return ;
	if (rules->forks && rules->forks != SEM_FAILED)
		sem_close(rules->forks);
	sem_unlink("/forks");
	if (rules->print && rules->print != SEM_FAILED)
		sem_close(rules->print);
	sem_unlink("/print");
	if (rules->eat_sem && rules->eat_sem != SEM_FAILED)
		sem_close(rules->eat_sem);
	sem_unlink("/eat");
	if (rules->pids)
		free(rules->pids);
	free(rules);
}

static void	print_death(t_philo *philo)
{
	sem_wait(philo->rules->print);
	printf("%ld %d died\n",
		gettime() - philo->rules->start_time,
		philo->name);
	exit(1);
}

void	*monitor(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	while (1)
	{
		if (gettime() - philo->last_meal >= philo->rules->die)
			print_death(philo);
		usleep(1000);
	}
	return (NULL);
}

void	philo_process(t_rules *rules, int name)
{
	t_philo		philo;
	pthread_t	monitor_thread;

	philo.name = name;
	philo.rules = rules;
	philo.last_meal = gettime();
	philo.nb_meal = 0;
	pthread_create(&monitor_thread, NULL, monitor, &philo);
	pthread_detach(monitor_thread);
	routine(&philo);
	exit(0);
}
