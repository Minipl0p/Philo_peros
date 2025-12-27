/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minilib.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miniplop <miniplop@42angouleme.fr>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/26 15:32:35 by miniplop          #+#    #+#             */
/*   Updated: 2025/12/27 13:47:20 by miniplop         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header/philo.h"

long	gettime(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000 + tv.tv_usec / 1000);
}

void	free_array(void **arr, int size)
{
	int	i;

	i = 0;
	while (i < size && arr[i])
		free(arr[i++]);
	free(arr);
}

void	*ft_calloc(size_t nmemb, size_t size)
{
	void	*alloc;
	size_t	i;

	if (nmemb == 0 || size == 0)
	{
		alloc = malloc(0);
		if (!alloc)
			return (NULL);
		return (alloc);
	}
	if (nmemb > ((size_t) - 1) / size)
		return (NULL);
	alloc = malloc(nmemb * size);
	if (!alloc)
		return (NULL);
	i = 0;
	while (i < nmemb * size)
		((char *)alloc)[i++] = 0;
	return (alloc);
}

long	philo_atol(char *str)
{
	long	res;

	res = 0;
	if (!str)
		return (0);
	while (*str)
	{
		res = 10 * res + (*str - '0');
		str++;
	}
	return (res);
}

void	destroy_forks(t_rules *rules)
{
	int	i;

	i = 0;
	while (i < rules->nb_philo)
	{
		if (rules->is_fork_mutexed[i] == 1)
			pthread_mutex_destroy(&(rules->forks[i]));
		i++;
	}
}
