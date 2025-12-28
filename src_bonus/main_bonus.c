/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miniplop <miniplop@42angouleme.fr>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/26 14:46:01 by miniplop          #+#    #+#             */
/*   Updated: 2025/12/28 19:26:33 by miniplop         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header/philo_bonus.h"

static void	kill_all(t_rules *rules)
{
	int	i;

	if (!rules || !rules->pids)
		return ;
	i = 0;
	while (i < rules->nb_philo)
	{
		if (rules->pids[i] > 0)
			kill(rules->pids[i], SIGTERM);
		i++;
	}
}

static void	*check_eat(void *args)
{
	t_rules	*rules;
	int		i;

	rules = (t_rules *)args;
	i = 0;
	while (i < rules->nb_philo)
	{
		sem_wait(rules->eat_sem);
		i++;
	}
	kill_all(rules);
	return (NULL);
}

static void	wait_philos(t_rules *rules)
{
	int		i;
	int		status;
	pid_t	pid;

	i = 0;
	while (i < rules->nb_philo)
	{
		pid = waitpid(-1, &status, 0);
		if (pid <= 0)
			break ;
		if (WIFEXITED(status) && WEXITSTATUS(status) == 1)
		{
			kill_all(rules);
			break ;
		}
		if (WIFSIGNALED(status))
			break ;
		i++;
	}
}

static void	create_philos(t_rules *rules)
{
	int	i;

	i = 0;
	while (i < rules->nb_philo)
	{
		rules->pids[i] = fork();
		if (rules->pids[i] == 0)
			philo_process(rules, i + 1);
		i++;
	}
}

int	main(int ac, char **av)
{
	t_rules		*rules;
	pthread_t	check_thread;

	if (!philo_pars(ac, av))
		return (1);
	rules = malloc(sizeof(t_rules));
	if (!rules)
		return (1);
	if (!init_rules(ac, av, rules))
	{
		free(rules);
		return (1);
	}
	create_philos(rules);
	if (rules->must_eat > 0)
	{
		pthread_create(&check_thread, NULL, check_eat, rules);
		pthread_detach(check_thread);
	}
	wait_philos(rules);
	clean_all(rules);
	return (0);
}
