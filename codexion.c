/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fdedieu <fdedieu@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/18 07:21:54 by fdedieu           #+#    #+#             */
/*   Updated: 2026/05/26 18:28:41 by fdedieu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	main(int argc, char *argv[])
{
	t_simulation	*sim;

	if (parsing_args(argv) == 0)
	{
		printf("Arguments KO\n");
		return (0);
	}
	if (argc != 9)
		return (0);
	sim = init_sim(argv);
	create_threads(sim);
	join_threads(sim);
	destroy_mutexes(sim);
	free_simulation(sim);
}
