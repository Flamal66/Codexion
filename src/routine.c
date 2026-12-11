/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fdedieu <fdedieu@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/18 15:01:42 by fdedieu           #+#    #+#             */
/*   Updated: 2026/05/18 15:01:42 by fdedieu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static bool	do_cycle(t_coder *coder)
{
	compile(coder);
	if (simulation_stopped(coder->sim))
	{
		release_dongles(coder);
		return (false);
	}
	release_dongles(coder);
	debug(coder);
	if (simulation_stopped(coder->sim))
		return (false);
	refactor(coder);
	return (true);
}

// Coders usage
void	*coder_routine(void *arg)
{
	t_coder	*coder;

	coder = (t_coder *)arg;
	while (!simulation_stopped(coder->sim))
	{
		if (coder->sim->number_of_coders == 1)
		{
			precise_sleep(coder->sim->time_to_burnout, coder->sim);
			return (false);
		}
		take_dongles(coder);
		if (simulation_stopped(coder->sim))
		{
			release_dongles(coder);
			break ;
		}
		if (!do_cycle(coder))
			break ;
	}
	return (NULL);
}
