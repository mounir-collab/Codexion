/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_2.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: manzar <manzar@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/21 17:24:54 by manzar            #+#    #+#             */
/*   Updated: 2026/04/25 12:45:12 by manzar           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	validate_time(char *str, int min)
{
	if (strlen(str))
	{
		if (is_int(str))
		{
			if (ft_atoi(str, LONG_MAX) >= min)
				return (1);
			return (0);
		}
		return (0);
	}
	return (0);
}

int	validate_dongle_cooldown(char *str)
{
	return (validate_time(str, 0));
}

int	validate_time_args(char *arg1, char *arg2, char *arg3, char *arg4)
{
	if (validate_time(arg1, 1))
	{
		if (validate_time(arg2, 1))
		{
			if (validate_time(arg3, 1))
			{
				if (validate_time(arg4, 1))
					return (1);
				return (0);
			}
			return (0);
		}
		return (0);
	}
	return (0);
}

int	validate_scheduler(char *str)
{
	if (!strcmp(str, "fifo"))
		return (1);
	if (!strcmp(str, "edf"))
		return (1);
	return (0);
}

long int get_time_ms() {

	struct timeval tv;
	
	gettimeofday(&tv , NULL);

	return (tv.tv_sec * 1000 + tv.tv_usec / 1000);
}
