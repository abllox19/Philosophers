/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asoumare <asoumare@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/25 15:59:21 by asoumare          #+#    #+#             */
/*   Updated: 2025/03/25 16:44:14 by asoumare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/philos.h"

void	init_philos_tab(t_table *table)
{
	int		i;
	long	z;

	i = 0;
	z = get_time();
	while (i < table->philo_nbr)
	{
		table->philo[i].philo_id = i + 1;
		table->philo[i].nb_repas_manger = 0;
		table->philo[i].time_beford_die = z;
		if (i + 1 != table->philo_nbr)
		table->philo[i].right_fork = &table->philo[i + 1].left_fork;
		else
		table->philo[i].right_fork = &table->philo[0].left_fork;
		pthread_mutex_init(&table->philo[i].left_fork, NULL);
		pthread_mutex_init(&table->philo[i].eat_mutex, NULL);
		pthread_mutex_init(&table->philo[i].eat_time, NULL);
		pthread_mutex_init(&table->philo[i].ph_mutex, NULL);
		table->philo[i].table = table;
		i++;
	}
	table->time = z;
}

void	*init_table(t_table *table, int ac, char **av)
{
	if (ac == 6)
		table->max_eats = ft_atol(av[5]);
	else
		table->max_eats = -1;
	table->all_alive = 1;
	table->philo_nbr = ft_atol(av[1]);
	table->time_to_die = ft_atol(av[2]);
	table->time_to_eat = ft_atol(av[3]);
	table->time_to_sleep = ft_atol(av[4]);
	table->philo = malloc(sizeof(t_philo) * table->philo_nbr);
	pthread_mutex_init(&table->all_alive_mutex, NULL);
	pthread_mutex_init(&table->print_mutex, NULL);
	if (!table->philo)
	{
		free(table->philo);
		free(table);
		return (NULL);
	}
	init_philos_tab(table);
	return (table);
}

void	created_threads(t_table *table)
{
	int	i;

	i = 0;
	while (i < table->philo_nbr)
	{
		pthread_create(&table->philo[i].thread, NULL, philo_routine,
			&table->philo[i]);
		i++;
	}
}

void	join_threads(t_table *table)
{
	int	i;

	i = 0;
	while (i < table->philo_nbr)
	{
		if (pthread_join(table->philo[i].thread, NULL) != 0)
			printf("error join philo number %d\n", i);
		i++;
	}
}
