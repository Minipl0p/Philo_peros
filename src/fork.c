/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fork.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pchazalm <pchazalm@42angouleme.fr>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/09 18:21:44 by pchazalm          #+#    #+#             */
/*   Updated: 2026/01/09 18:29:45 by pchazalm         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header/philo.h"

int	left_fork(t_philos *p)
{
	return (p->name - 1);
}

int	right_fork(t_philos *p)
{
	return (p->name % p->rules->nb_philo);
}
