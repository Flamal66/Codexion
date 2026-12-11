/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fdedieu <fdedieu@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/18 07:30:17 by fdedieu           #+#    #+#             */
/*   Updated: 2026/05/26 18:57:17 by fdedieu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

// Initialize all tests
int	parsing_args(char *argv[])
{
	int	i;

	i = 1;
	if (check_len(argv) != 9)
	{
		printf("Number of arguments invalid\n");
		return (0);
	}
	else
	{
		while (i < 9)
		{
			if (check_arg(argv[i], i) != 1)
				return (0);
			i++;
		}
		return (1);
	}
}

// Check args
int	check_arg(char *arg, int id)
{
	int	num;

	num = 0;
	if (id == 8)
	{
		if (strcmp(arg, "fifo") != 0)
		{
			if (strcmp(arg, "edf") != 0)
			{
				printf("Scheduler must be 'fifo' or 'edf'\n");
				return (0);
			}
		}
	}
	else
	{
		if (check_digit(arg) == 0)
			return (0);
		num = atoi(arg);
		if (check_positive(num) == 0)
			return (0);
	}
	return (1);
}

// Return the number of args
int	check_len(char *argv[])
{
	int	i;
	int	count;

	i = 0;
	count = 0;
	while (argv[i] != NULL)
	{
		count += 1;
		i++;
	}
	return (count);
}

// Check if the arg is a number
int	check_digit(char *arg)
{
	int	i;

	i = 0;
	while (arg[i] != '\0')
	{
		if (!ft_isdigit(arg[i]))
		{
			printf("Error: Arg must be an integer\n");
			return (0);
		}
		i++;
	}
	return (1);
}

// Check if a number is positive or not
int	check_positive(int num)
{
	if (num <= 0)
	{
		printf("Integer must be positive\n");
		return (0);
	}
	return (1);
}
