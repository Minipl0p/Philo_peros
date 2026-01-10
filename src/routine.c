/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pchazalm <pchazalm@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/26 22:07:34 by miniplop          #+#    #+#             */
/*   Updated: 2026/01/10 12:46:53 by pchazalm         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header/philo.h"
#include <pthread.h>
#include <unistd.h>

static void	print_event(t_rules *rules, t_philos *philo, char *msg)
{
	pthread_mutex_lock(&(rules->state));
	if (rules->is_finish == 0)
	{
		pthread_mutex_lock(&(rules->screen));
		printf("%ld %d %s\n", gettime() - rules->start_time, philo->name, msg);
		pthread_mutex_unlock(&(rules->screen));
	}
	pthread_mutex_unlock(&(rules->state));
}

static void	lock_forks(t_philos *philo)
{
	if (philo->name % 2 == 0)
	{
		pthread_mutex_lock(&(philo->rules->forks[right_fork(philo)]));
		print_event(philo->rules, philo, "has taken a fork");
		pthread_mutex_lock(&(philo->rules->forks[left_fork(philo)]));
		print_event(philo->rules, philo, "has taken a fork");
	}
	else
	{
		pthread_mutex_lock(&(philo->rules->forks[left_fork(philo)]));
		print_event(philo->rules, philo, "has taken a fork");
		pthread_mutex_lock(&(philo->rules->forks[right_fork(philo)]));
		print_event(philo->rules, philo, "has taken a fork");
	}
}

static void	philo_usleep(t_philos *philo, int usleep_time)
{
	int	i;

	i = 0;
	while (i < (usleep_time * 1000))
	{
		usleep(100);
		i += 100;
		// if (i % 10000 == 0)
		// {
			pthread_mutex_lock(&(philo->rules->state));
			if (philo->rules->is_finish == 1)
			{
				pthread_mutex_unlock(&(philo->rules->state));
				break ;
			}
			pthread_mutex_unlock(&(philo->rules->state));
		// }
	}
}

static void	eat(t_philos *philo)
{
	lock_forks(philo);
	print_event(philo->rules, philo, "is eating");
	pthread_mutex_lock(&(philo->rules->state));
	philo->last_meal = gettime() - philo->rules->start_time;
	philo->nb_meal++;
	pthread_mutex_unlock(&(philo->rules->state));
	// philo_usleep(philo, philo->rules->eat);
	usleep(1000 * philo->rules->eat);
	pthread_mutex_unlock(&(philo->rules->forks[left_fork(philo)]));
	pthread_mutex_unlock(&(philo->rules->forks[right_fork(philo)]));
}

void	*routine(void *arg)
{
	t_philos	*philo;

	philo = (t_philos *)arg;
	if (philo->rules->nb_philo == 1)
	{
		print_event(philo->rules, philo, "has taken a fork");
		usleep(philo->rules->die * 1000);
		return (NULL);
	}
	while (1)
	{
		usleep(50);
		pthread_mutex_lock(&(philo->rules->state));
		if (philo->rules->is_finish == 1)
		{
			pthread_mutex_unlock(&(philo->rules->state));
			break ;
		}
		pthread_mutex_unlock(&(philo->rules->state));
		eat(philo);
		// print_event(philo->rules, philo, "is sleeping");
		usleep(1000 * philo->rules->sleep);
		philo_usleep(philo, philo->rules->sleep);
		print_event(philo->rules, philo, "is thinking");
	}
	return (NULL);
}
