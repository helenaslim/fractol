/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hslim <hslim@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/17 11:27:19 by hslim             #+#    #+#             */
/*   Updated: 2026/01/26 20:24:52 by hslim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

int	ft_strcmp(const char *s1, const char *s2)
{
	unsigned int	i;

	i = 0;
	while (s1[i] != '\0' && s2[i] != '\0')
	{
		if ((unsigned char)s1[i] != (unsigned char)s2[i])
			return ((unsigned char)s1[i] - (unsigned char)s2[i]);
		i++;
	}
	return ((unsigned char)s1[i] - (unsigned char)s2[i]);
}

static double	read_fraction(const char *s)
{
	double	result;
	double	factor;

	result = 0.0;
	factor = 0.1;
	while (*s >= '0' && *s <= '9')
	{
		result += (*s - '0') * factor;
		factor *= 0.1;
		s++;
	}
	return (result);
}

double	ft_atof(const char *s)
{
	double	result;
	int		sign;

	result = 0.0;
	sign = 1;
	if (*s == '-' || *s == '+')
	{
		if (*s == '-')
			sign = -1;
		s++;
	}
	while (*s >= '0' && *s <= '9')
	{
		result = result * 10.0 + (*s - '0');
		s++;
	}
	if (*s == '.')
		result += read_fraction(s + 1);
	return (result * sign);
}
