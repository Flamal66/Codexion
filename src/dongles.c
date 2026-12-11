/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongles.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fdedieu <fdedieu@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/19 15:20:40 by fdedieu           #+#    #+#             */
/*   Updated: 2026/05/28 15:59:58 by fdedieu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

// define the order of dongles lock
void	get_dongles_order(t_coder *coder)
{
	if (coder->id % 2 == 0)
	{
		coder->first = coder->left;
		coder->second = coder->right;
	}
	else
	{
		coder->first = coder->right;
		coder->second = coder->left;
	}
}

static void	wait_access(t_coder *coder)
{
	while ((!simulation_stopped(coder->sim))
		&& (coder->first->queue_size == 0
			|| coder->first->queue[0].coder != coder))
	{
		pthread_cond_wait(&coder->first->cond,
			&coder->first->mutex);
	}
	while (get_time_ms()
		- coder->first->last_release
		< coder->sim->dongle_cooldown)
	{
		pthread_mutex_unlock(&coder->first->mutex);
		coder->first_locked = false;
		precise_sleep(1, coder->sim);
		pthread_mutex_lock(&coder->first->mutex);
		coder->first_locked = true;
	}
}

// Takes 2 dongles if possible
void	take_dongles(t_coder *coder)
{
	t_request	req;

	get_dongles_order(coder);
	req.coder = coder;
	req.timestamp = get_time_ms();
	req.deadline = coder->last_compile + coder->sim->time_to_burnout;
	pthread_mutex_lock(&coder->first->mutex);
	coder->first_locked = true;
	add_request(coder->first, req, coder->sim);
	wait_access(coder);
	pthread_mutex_lock(&coder->second->mutex);
	coder->second_locked = true;
	if (simulation_stopped(coder->sim))
	{
		release_dongles(coder);
		return ;
	}
	log_state(coder, "Has taken a dongle");
	log_state(coder, "Has taken a dongle");
	remove_request(coder->first, &req, coder->sim);
}

// release dongles
void	release_dongles(t_coder *coder)
{
	if (coder->second_locked)
	{
		coder->second->last_release = get_time_ms();
		pthread_cond_broadcast(&coder->second->cond);
		pthread_mutex_unlock(&coder->second->mutex);
		coder->second_locked = false;
	}
	if (coder->first_locked)
	{
		coder->first->last_release = get_time_ms();
		pthread_cond_broadcast(&coder->first->cond);
		pthread_mutex_unlock(&coder->first->mutex);
		coder->first_locked = false;
	}
}
