/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   logging.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fdedieu <fdedieu@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/19 13:03:51 by fdedieu           #+#    #+#             */
/*   Updated: 2026/06/04 18:15:13 by fdedieu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

// Secure display of the logs
void	log_state(t_coder *coder, char *msg)
{
	long	time;

	pthread_mutex_lock(&coder->sim->log_mutex);
	time = get_time_ms() - coder->sim->start_time;
	if (simulation_stopped(coder->sim))
	{
		pthread_mutex_unlock(&coder->sim->log_mutex);
		return ;
	}
	printf("%ld %d %s\n", time, coder->id, msg);
	pthread_mutex_unlock(&coder->sim->log_mutex);
}

void	log_burnout(t_coder *coder, char *msg)
{
	long	time;

	pthread_mutex_lock(&coder->sim->log_mutex);
	time = get_time_ms() - coder->sim->start_time;
	printf("%ld %d %s\n", time, coder->id, msg);
	pthread_mutex_unlock(&coder->sim->log_mutex);
}
