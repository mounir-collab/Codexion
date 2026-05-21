/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: manzar <manzar@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/21 15:35:07 by manzar            #+#    #+#             */
/*   Updated: 2026/05/21 16:32:16 by manzar           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	ft_parse_args(char **argv, int argc, t_args * arguments)
{
	if (argc != 8)
		return (0);
	if (!validate_arg1(argv[0]))
		return (0);
	arguments->number_of_coders = ft_atoi(argv[0], INT_MAX);
	if (!validate_time_args(argv[1], argv[2], argv[3], argv[4]))
		return (0);
	arguments->time_to_burnout = ft_atoi(argv[1], LONG_MAX);
	arguments->time_to_compile = ft_atoi(argv[2], LONG_MAX);
	arguments->time_to_debug = ft_atoi(argv[3], LONG_MAX);
	arguments->time_to_refactor = ft_atoi(argv[4], LONG_MAX);
	if (!validate_compiles(argv[5]))
		return (0);
	arguments->number_of_compiles_required = ft_atoi(argv[5], INT_MAX);
	if (!validate_dongle_cooldown(argv[6]))
		return (0);
	arguments->dongle_cooldown = ft_atoi(argv[6], LONG_MAX);
	if (!validate_scheduler(argv[7]))
		return (0);
	if (strcmp(argv[7], "fifo") == 0)
		arguments->scheduler = 0;
	else if (strcmp(argv[7], "edf") == 0)
		arguments->scheduler = 1;
	// printf("%d\n",arguments->scheduler);
	return (1);
}
