/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   actions.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fdedieu <fdedieu@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/20 13:57:20 by fdedieu           #+#    #+#             */
/*   Updated: 2026/05/26 18:29:20 by fdedieu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	precise_sleep(long time, t_simulation *sim)
{
	long	start;

	start = get_time_ms();
	while (!simulation_stopped(sim))
	{
		if (get_time_ms() - start >= time)
			break ;
		usleep(500);
	}
}

void	compile(t_coder *coder)
{
	pthread_mutex_lock(&coder->state_mutex);
	coder->last_compile = get_time_ms();
	coder->compile_count++;
	pthread_mutex_unlock(&coder->state_mutex);
	log_state(coder, "is compiling");
	precise_sleep(coder->sim->time_to_compile, coder->sim);
}

void	debug(t_coder *coder)
{
	if (simulation_stopped(coder->sim))
		return ;
	log_state(coder, "is debugging");
	precise_sleep(coder->sim->time_to_debug, coder->sim);
}

void	refactor(t_coder *coder)
{
	if (simulation_stopped(coder->sim))
		return ;
	log_state(coder, "is refactoring");
	precise_sleep(coder->sim->time_to_refactor, coder->sim);
}
