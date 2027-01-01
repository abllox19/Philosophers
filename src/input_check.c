/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   input_check.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asoumare <asoumare@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/25 15:59:16 by asoumare          #+#    #+#             */
/*   Updated: 2025/03/25 16:38:48 by asoumare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/philos.h"

int	arg_is_num(char *av)
{
	int	i;

	i = 0;
	while ((av[i] >= 9 && av[i] <= 13) || av[i] == 32)
			i++;
	if ((av[i]) == '+' && av[i + 1] != '\0')
		i++;
	if (av[i] == '-')
		return (0);
	if (!is_digit(av[i]))
		return (0);
	while (av[i])
	{
		if (!is_digit(av[i]))
			return (0);
		i++;
	}
	return (1);
}

int	valid_arg(int ac, char **av)
{
	int	i;

	if (ac < 5 || ac > 6)
		ft_error("invalid arg : ./philo "
			"'number_of_philosopher'"
			" 'time_to_die' 'time_to_eat' 'time_to_sleep'"
			" ('number_of_times_each_philosopher_must_eat')");
	i = 1;
	while (i < ac)
	{
		if (ft_atol(av[i]) <= 0)
			ft_error("arguments is not positive numbers !");
		if (!arg_is_num(av[i]))
			ft_error("Only digit characers !");
		i++;
	}
	return (1);
}
