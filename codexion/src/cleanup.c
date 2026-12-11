/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fdedieu <fdedieu@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/20 15:11:19 by fdedieu           #+#    #+#             */
/*   Updated: 2026/05/26 18:29:17 by fdedieu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

//destroy mutexes at the end
void	destroy_mutexes(t_simulation *sim)
{
	int	i;

	i = 0;
	pthread_mutex_destroy(&sim->log_mutex);
	while (i < sim->number_of_coders)
	{
		pthread_mutex_destroy(&sim->dongles[i].mutex);
		pthread_mutex_destroy(&sim->coders[i].state_mutex);
		pthread_cond_destroy(&sim->dongles[i].cond);
		free(sim->dongles[i].queue);
		i++;
	}
}

// free the mallocs
void	free_simulation(t_simulation *sim)
{
	free(sim->coders);
	free(sim->dongles);
	free(sim);
}
