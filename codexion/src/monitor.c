/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fdedieu <fdedieu@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/19 15:33:11 by fdedieu           #+#    #+#             */
/*   Updated: 2026/06/04 18:16:00 by fdedieu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

// Watch the simulation
void	*monitor_routine(void *arg)
{
	t_simulation	*sim;

	sim = (t_simulation *)arg;
	while (!sim->stop)
	{
		if (!check_burnout(sim))
		{
			return (NULL);
		}
		if (check_finished(sim))
		{
			stop_simulation(sim);
			return (NULL);
		}
		usleep(1000);
	}
	return (NULL);
}

// check if a coder is in a burnout state
int	check_burnout(t_simulation *sim)
{
	int	i;

	i = 0;
	while (i < sim->number_of_coders)
	{
		pthread_mutex_lock(&sim->coders[i].state_mutex);
		if (get_time_ms() - sim->coders[i].last_compile
			> sim->time_to_burnout)
		{
			pthread_mutex_unlock(&sim->coders[i].state_mutex);
			stop_simulation(sim);
			log_burnout(&sim->coders[i], "burned out");
			return (0);
		}
		pthread_mutex_unlock(&sim->coders[i].state_mutex);
		i++;
	}
	return (1);
}

// check if the simulation is finished
int	check_finished(t_simulation *sim)
{
	int	finished;
	int	i;

	finished = 0;
	i = 0;
	while (i < sim->number_of_coders)
	{
		pthread_mutex_lock(&sim->coders[i].state_mutex);
		if (sim->coders[i].compile_count >= sim->compiles_require)
			finished++;
		pthread_mutex_unlock(&sim->coders[i].state_mutex);
		i++;
	}
	if (finished == sim->number_of_coders)
	{
		return (1);
	}
	else
		return (0);
}
