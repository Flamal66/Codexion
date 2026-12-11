/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fdedieu <fdedieu@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/18 14:39:30 by fdedieu           #+#    #+#             */
/*   Updated: 2026/05/18 14:39:30 by fdedieu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

// Initialize the simulation
t_simulation	*init_sim(char *argv[])
{
	t_simulation	*sim;

	sim = malloc(sizeof(t_simulation));
	if (!sim)
		return (NULL);
	sim->number_of_coders = atoi(argv[1]);
	sim->start_time = get_time_ms();
	sim->time_to_burnout = atoi(argv[2]);
	sim->time_to_compile = atoi(argv[3]);
	sim->time_to_debug = atoi(argv[4]);
	sim->time_to_refactor = atoi(argv[5]);
	sim->compiles_require = atoi(argv[6]);
	sim->dongle_cooldown = atoi(argv[7]);
	sim->stop = 0;
	define_scheduler(sim, argv[8]);
	init_dongles(sim);
	init_coders(sim);
	pthread_mutex_init(&sim->log_mutex, NULL);
	pthread_mutex_init(&sim->stop_mutex, NULL);
	return (sim);
}

// Initialize coders
void	init_coders(t_simulation *sim)
{
	int	i;

	sim->coders = malloc(sizeof(t_coder) * sim->number_of_coders);
	if (!sim->coders)
		return ;
	i = 0;
	while (i < sim->number_of_coders)
	{
		sim->coders[i].id = i + 1;
		sim->coders[i].sim = sim;
		sim->coders[i].compile_count = 0;
		sim->coders[i].left = &sim->dongles[i];
		pthread_mutex_init(&sim->coders[i].state_mutex, NULL);
		if (sim->number_of_coders != 1)
		{
			sim->coders[i].right = &sim->dongles[
				(i + 1) % sim->number_of_coders
			];
		}
		else
			sim->coders[i].right = NULL;
		sim->coders[i].last_compile = sim->start_time;
		i++;
	}
}

// Initialize dongles
void	init_dongles(t_simulation *sim)
{
	int	i;

	i = 0;
	sim->dongles = malloc(sizeof(t_dongle) * sim->number_of_coders);
	if (!sim->dongles)
		return ;
	while (i < sim->number_of_coders)
	{
		pthread_mutex_init(&sim->dongles[i].mutex, NULL);
		pthread_cond_init(&sim->dongles[i].cond, NULL);
		sim->dongles[i].available = 1;
		sim->dongles[i].queue_size = 0;
		sim->dongles[i].last_release = 0;
		sim->dongles[i].queue = malloc(
				sizeof(t_request)
				* sim->number_of_coders);
		i++;
	}
}
