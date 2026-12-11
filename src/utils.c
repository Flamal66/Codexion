/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fdedieu <fdedieu@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/19 13:24:41 by fdedieu           #+#    #+#             */
/*   Updated: 2026/06/04 18:06:06 by fdedieu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

// return the time in ms since the beggining of the program
long	get_time_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return ((tv.tv_sec * 1000) + (tv.tv_usec / 1000));
}

// return the right scheduler
void	define_scheduler(t_simulation *sim, char *arg)
{
	if (strcmp(arg, "fifo") == 0)
		sim->scheduler = FIFO;
	else if (strcmp(arg, "edf") == 0)
		sim->scheduler = EDF;
}

// check if simulation is stopped
int	simulation_stopped(t_simulation *sim)
{
	int	stop;

	pthread_mutex_lock(&sim->stop_mutex);
	stop = sim->stop;
	pthread_mutex_unlock(&sim->stop_mutex);
	return (stop);
}

// Called to stop simulation
void	stop_simulation(t_simulation *sim)
{
	pthread_mutex_lock(&sim->stop_mutex);
	sim->stop = 1;
	pthread_mutex_unlock(&sim->stop_mutex);
}

int	ft_isdigit(int c)
{
	if (c >= '0' && c <= '9')
		return (1);
	else
		return (0);
}
