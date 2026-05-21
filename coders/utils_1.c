/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_1.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: manzar <manzar@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/21 17:23:54 by manzar            #+#    #+#             */
/*   Updated: 2026/05/19 11:17:54 by manzar           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	ft_atoi(char *str, unsigned long int Overflow_area)
{
	int					i;
	unsigned long int	result;

	result = 0;
	i = 0;
	if (str[i] == '+')
	{
		i += 1;
	}
	while (str[i])
	{
		result = (result * 10) + str[i++] - '0';
		if (result > Overflow_area)
			return (-1);
	}
	return (result);
}

int	is_int(char *str)
{
	int	i;

	i = 0;
	if (str[i] == '-' || str[i] == '+')
		if (str[i] == '-')
			return (0);
	i += 1;
	while (str[i])
	{
		if (str[i] >= '0' && str[i] <= '9')
			i++;
		else
			return (0);
	}
	return (1);
}

int	validate_arg(char *str, int min)
{
	if (strlen(str))
	{
		if (is_int(str))
		{
			if (ft_atoi(str, MAX_INT) >= min)
				return (1);
			return (0);
		}
		return (0);
	}
	return (0);
}

int	validate_arg1(char *str)
{
	return (validate_arg(str, 1));
}

int	validate_compiles(char *str)
{
	return (validate_arg(str, 0));
}
