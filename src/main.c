/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asoumare <asoumare@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/25 15:59:12 by asoumare          #+#    #+#             */
/*   Updated: 2025/03/25 16:18:58 by asoumare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/philos.h"

int	main(int ac, char **av)
{
	t_table	table;

	if (!valid_arg(ac, av))
		return (1);
	memset(&table, 0, sizeof(t_table));
	init_table(&table, ac, av);
	created_threads(&table);
	while (1)
	{
		if (!check_philos(&table))
			break ;
	}
	join_threads(&table);
	destroy_all(&table);
	return (0);
}

/*-fsanitize=thread*/
