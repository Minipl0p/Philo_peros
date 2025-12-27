/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pars.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miniplop <miniplop@42angouleme.fr>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/26 15:06:31 by miniplop          #+#    #+#             */
/*   Updated: 2025/12/27 10:14:48 by miniplop         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header/philo.h"

static int	is_in_limit(char *str, int i)
{
	long	res;

	res = philo_atol(str);
	if ((res > 2147483647 || res <= 0) && (i == 1 || i == 5))
	{
		write(2, "nb_philo and must_eat muste be 0 < x < INTMAX\n", 46);
		return (0);
	}
	else if (res <= 0)
	{
		write(2, "args shoul'd be > 0\n", 20);
		return (0);
	}
	return (1);
}

static int	is_digit(char c)
{
	static const unsigned char	hash[127] = {['0'] = 1, ['1'] = 1, ['2'] = 1,
		['3'] = 1, ['4'] = 1, ['5'] = 1, ['6'] = 1,
		['7'] = 1, ['8'] = 1, ['9'] = 1};
	unsigned char				uc;

	uc = (unsigned char)c;
	return ((int)hash[uc]);
}

int	philo_pars(int ac, char **av)
{
	int		i;
	int		j;

	i = 1;
	if (ac < 5 || ac > 6)
	{
		write(2, "must have 5 or 6 args\n", 22);
		return (0);
	}
	while (i < ac)
	{
		j = 0;
		while (av[i][j])
		{
			if (!is_digit(av[i][j]))
			{
				write(2, "Only digits are tolerate (no other symbols)\n", 44);
				return (0);
			}
			j++;
		}
		if (!is_in_limit(av[i], i))
			return (0);
		i++;
	}
	return (1);
}
