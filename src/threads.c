/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   threads.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fdedieu <fdedieu@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/18 14:56:47 by fdedieu           #+#    #+#             */
/*   Updated: 2026/05/18 14:56:47 by fdedieu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

// Threads initialization
int	create_threads(t_simulation *sim)
{
	int	i;

	i = 0;
	while (i < sim->number_of_coders)
	{
		if (pthread_create(&sim->coders[i].thread,
				NULL,
				&coder_routine,
				&sim->coders[i]) != 0)
		{
			printf("Error creating thread for coder %d\n", sim->coders[i].id);
			return (0);
		}
		i++;
	}
	pthread_create(&sim->monitor_thread, NULL, &monitor_routine, sim);
	return (1);
}

// Check if threads are finished before the end of the program
void	join_threads(t_simulation *sim)
{
	int	i;

	i = 0;
	while (i < sim->number_of_coders)
	{
		pthread_join(sim->coders[i].thread, NULL);
		i++;
	}
	pthread_join(sim->monitor_thread, NULL);
}
