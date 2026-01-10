/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miniplop <miniplop@42angouleme.fr>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/26 22:07:34 by miniplop          #+#    #+#             */
/*   Updated: 2026/01/10 12:46:50 by pchazalm         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header/philo_bonus.h"

static void	print_event(t_philo *philo, char *msg)
{
	sem_wait(philo->rules->print);
	printf("%ld %d %s\n",
		gettime() - philo->rules->start_time,
		philo->name, msg);
	sem_post(philo->rules->print);
}

static void	eat(t_philo *philo)
{
	sem_wait(philo->rules->forks);
	print_event(philo, "has taken a fork");
	sem_wait(philo->rules->forks);
	print_event(philo, "has taken a fork");
	print_event(philo, "is eating");
	philo->last_meal = gettime();
	philo->nb_meal++;
	usleep(philo->rules->eat * 1000);
	sem_post(philo->rules->forks);
	sem_post(philo->rules->forks);
	if (philo->rules->must_eat > 0
		&& philo->nb_meal == philo->rules->must_eat)
		sem_post(philo->rules->eat_sem);
}

void	*routine(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	if (philo->rules->nb_philo == 1)
	{
		print_event(philo, "has taken a fork");
		usleep(philo->rules->die * 1000);
		exit(1);
	}
	while (1)
	{
		usleep(50);
		eat(philo);
		print_event(philo, "is sleeping");
		usleep(philo->rules->sleep * 1000);
		print_event(philo, "is thinking");
	}
	return (NULL);
}
