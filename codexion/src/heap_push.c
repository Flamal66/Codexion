/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap_push.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fdedieu <fdedieu@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/26 19:07:44 by fdedieu           #+#    #+#             */
/*   Updated: 2026/05/26 19:07:44 by fdedieu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	swap_request(t_request *a, t_request *b)
{
	t_request	tmp;

	tmp = *a;
	*a = *b;
	*b = tmp;
}

// Check if parent request has higher priority than child request
bool	request_has_priority(t_request *a, t_request *b, t_simulation *sim)
{
	if (sim->scheduler == FIFO)
	{
		if (a->timestamp != b->timestamp)
			return (a->timestamp < b->timestamp);
		return (a->coder->id < b->coder->id);
	}
	if (a->deadline != b->deadline)
		return (a->deadline < b->deadline);
	return (a->coder->id < b->coder->id);
}

static void	sift_up(t_dongle *dongle, int index, t_simulation *sim)
{
	int	parent;

	while (index > 0)
	{
		parent = (index - 1) / 2;
		if (request_has_priority(&dongle->queue[parent],
				&dongle->queue[index],
				sim))
			break ;
		swap_request(&dongle->queue[parent],
			&dongle->queue[index]);
		index = parent;
	}
}

void	heap_push(t_dongle *dongle, t_request req, t_simulation *sim)
{
	dongle->queue[dongle->queue_size] = req;
	sift_up(dongle, dongle->queue_size, sim);
	dongle->queue_size++;
}
