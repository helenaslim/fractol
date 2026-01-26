/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hslim <hslim@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/17 11:27:29 by hslim             #+#    #+#             */
/*   Updated: 2026/01/26 19:36:55 by hslim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

static void	init_params(t_fractol *f, t_fractal_type type)
{
	f->width = WIDTH;
	f->height = HEIGHT;
	f->max_iter = 60;
	f->zoom = 1.0;
	f->center_re = 0.0;
	f->center_im = 0.0;
	f->type = type;
	f->julia_cr = -0.8;
	f->julia_ci = 0.156;
	if (type == FRACTAL_MANDELBROT)
		f->center_re = -0.5;
	if (type == FRACTAL_UNIVERSE)
	{
		f->zoom = 1.3;
		f->center_re = 0.0;
		f->center_im = 0.0;
	}
}

static const char	*get_title(t_fractol *f)
{
	if (f->type == FRACTAL_MANDELBROT)
		return ("Mandelbrot");
	else if (f->type == FRACTAL_JULIA)
		return ("Julia");
	else if (f->type == FRACTAL_UNIVERSE)
		return ("Parallel Universe");
	return ("Fract-ol");
}

static int	init_mlx_and_image(t_fractol *f)
{
	const char	*title;

	f->mlx = mlx_init();
	if (f->mlx == NULL)
		return (1);
	title = get_title(f);
	f->win = mlx_new_window(f->mlx, f->width, f->height, (char *)title);
	if (f->win == NULL)
		return (1);
	f->img.img = mlx_new_image(f->mlx, f->width, f->height);
	if (f->img.img == NULL)
		return (1);
	f->img.addr = mlx_get_data_addr(f->img.img, &f->img.bpp,
			&f->img.line_len, &f->img.endian);
	if (f->img.addr == NULL)
		return (1);
	return (0);
}

int	init_fractol(t_fractol *f, t_fractal_type type)
{
	init_params(f, type);
	if (init_mlx_and_image(f) != 0)
		return (1);
	return (0);
}
