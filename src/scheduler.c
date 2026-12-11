/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scheduler.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fdedieu <fdedieu@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/25 09:36:00 by fdedieu           #+#    #+#             */
/*   Updated: 2026/05/26 19:34:03 by fdedieu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

// add a dongle request to the queue
void	add_request(t_dongle *dongle, t_request req, t_simulation *sim)
{
	heap_push(dongle, req, sim);
}

// remove a dongle request to the queue
void	remove_request(t_dongle *dongle, t_request *req, t_simulation *sim)
{
	heap_remove(dongle, req->coder, sim);
}
