/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitoring.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miniplop <miniplop@42angouleme.fr>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/27 09:38:18 by miniplop          #+#    #+#             */
/*   Updated: 2025/12/27 10:06:08 by miniplop         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header/philo.h"

static void	print_death(t_rules *rules, t_philos *philo)
{
	pthread_mutex_lock(&(rules->screen));
	printf("%ld %d died\n", gettime() - rules->start_time, philo->name);
	pthread_mutex_unlock(&(rules->screen));
}

static int	all_philos_ate(t_philos **philos, t_rules *rules)
{
	int	i;
	int	count;

	if (rules->must_eat < 0)
		return (0);
	i = 0;
	count = 0;
	while (i < rules->nb_philo)
	{
		if (philos[i]->nb_meal >= rules->must_eat)
			count++;
		i++;
	}
	if (count == rules->nb_philo)
		return (1);
	return (0);
}

static int	is_death(t_rules *rules, t_philos **philos)
{
	int	i;

	i = 0;
	while (i < rules->nb_philo)
	{
		if ((gettime() - rules->start_time) - philos[i]->last_meal
			>= rules->die)
		{
			print_death(rules, philos[i]);
			rules->is_finish = 1;
			pthread_mutex_unlock(&(rules->state));
			return (1);
		}
		i++;
	}
	return (0);
}

void	*monitor(void *args)
{
	t_philos	**philos;
	t_rules		*rules;

	philos = (t_philos **)args;
	rules = philos[0]->rules;
	while (1)
	{
		pthread_mutex_lock(&(rules->state));
		if (rules->is_finish == 1)
		{
			pthread_mutex_unlock(&(rules->state));
			break ;
		}
		if (is_death(rules, philos))
			break ;
		if (all_philos_ate(philos, rules) == 1)
			rules->is_finish = 1;
		pthread_mutex_unlock(&(rules->state));
		usleep(1000);
	}
	return (NULL);
}
