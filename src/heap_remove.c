/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap_remove.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fdedieu <fdedieu@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/26 19:11:12 by fdedieu           #+#    #+#             */
/*   Updated: 2026/05/26 19:11:12 by fdedieu          ###   ########.fr       */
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

static void	sift_down(t_dongle *dongle, int index, t_simulation *sim)
{
	int	left;
	int	right;
	int	smallest;

	while (1)
	{
		left = (index * 2) + 1;
		right = (index * 2) + 2;
		smallest = index;
		if (left < dongle->queue_size
			&& request_has_priority(&dongle->queue[left],
				&dongle->queue[smallest], sim))
			smallest = left;
		if (right < dongle->queue_size
			&& request_has_priority(&dongle->queue[right],
				&dongle->queue[smallest], sim))
			smallest = right;
		if (smallest == index)
			break ;
		swap_request(&dongle->queue[index],
			&dongle->queue[smallest]);
		index = smallest;
	}
}

void	heap_remove(t_dongle *dongle, t_coder *coder, t_simulation *sim)
{
	int	i;

	i = 0;
	while (i < dongle->queue_size)
	{
		if (dongle->queue[i].coder == coder)
			break ;
		i++;
	}
	if (i == dongle->queue_size)
		return ;
	dongle->queue_size--;
	dongle->queue[i] = dongle->queue[dongle->queue_size];
	sift_down(dongle, i, sim);
}
