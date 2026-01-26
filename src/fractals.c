/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fractals.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hslim <hslim@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/17 11:27:52 by hslim             #+#    #+#             */
/*   Updated: 2026/01/26 17:54:56 by hslim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

static void	pixel_to_complex(t_fractol *f, int x, int y, double c[2])
{
	double	scale;

	scale = 4.0 / (double)f->width / f->zoom;
	c[0] = f->center_re + (x - f->width / 2.0) * scale;
	c[1] = f->center_im + (y - f->height / 2.0) * scale;
}

static double	smooth_escape(double zr, double zi, int i)
{
	double	mag;

	mag = sqrt(zr * zr + zi * zi);
	if (mag <= 0.0)
		return ((double)i);
	return (i + 1 - log(log(mag)) / log(2.0));
}

static double	iter_mandelbrot(t_fractol *f, int x, int y)
{
	double	c[2];
	double	z[2];
	double	tmp;
	int		i;

	pixel_to_complex(f, x, y, c);
	z[0] = 0.0;
	z[1] = 0.0;
	i = 0;
	while ((z[0] * z[0] + z[1] * z[1] <= 4.0) && i < f->max_iter)
	{
		tmp = z[0] * z[0] - z[1] * z[1] + c[0];
		z[1] = 2.0 * z[0] * z[1] + c[1];
		z[0] = tmp;
		i++;
	}
	if (i == f->max_iter)
		return (-1.0);
	return (smooth_escape(z[0], z[1], i));
}

static double	iter_julia_core(t_fractol *f, int x, int y,
		double c[2])
{
	double	z[2];
	double	tmp;
	int		i;

	pixel_to_complex(f, x, y, z);
	i = 0;
	while ((z[0] * z[0] + z[1] * z[1] <= 4.0) && i < f->max_iter)
	{
		tmp = z[0] * z[0] - z[1] * z[1] + c[0];
		z[1] = 2.0 * z[0] * z[1] + c[1];
		z[0] = tmp;
		i++;
	}
	if (i == f->max_iter)
		return (-1.0);
	return (smooth_escape(z[0], z[1], i));
}

double	get_smooth_iter(t_fractol *f, int x, int y)
{
	double	c[2];

	if (f->type == FRACTAL_MANDELBROT)
		return (iter_mandelbrot(f, x, y));
	if (f->type == FRACTAL_JULIA)
	{
		c[0] = f->julia_cr;
		c[1] = f->julia_ci;
		return (iter_julia_core(f, x, y, c));
	}
	if (f->type == FRACTAL_UNIVERSE)
	{
		c[0] = -0.4;
		c[1] = 0.6;
		return (iter_julia_core(f, x, y, c));
	}
	return (-1.0);
}
