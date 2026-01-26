/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hslim <hslim@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/17 11:27:13 by hslim             #+#    #+#             */
/*   Updated: 2026/01/26 19:35:02 by hslim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

static int	psychedelic_color(t_fractol *f, double t)
{
	double	shift;
	double	x;
	int		r;
	int		g;
	int		b;

	if (t < 0.0)
		return (0x02030A);
	if (t > 1.0)
		t = 1.0;
	shift = 0.3 * log(f->zoom + 1.0);
	x = 6.28318530718 * (t + shift);
	r = (int)(128.0 + 127.0 * sin(x));
	g = (int)(128.0 + 127.0 * sin(x + 2.09439510239));
	b = (int)(128.0 + 127.0 * sin(x + 4.18879020479));
	return ((r << 16) | (g << 8) | b);
}

static int	get_color(t_fractol *f, double iter_smooth)
{
	double	t;

	if (iter_smooth < 0.0)
		return (0x02030A);
	t = iter_smooth / (double)f->max_iter;
	return (psychedelic_color(f, t));
}

static void	put_pixel(t_fractol *f, int x, int y, int color)
{
	char	*dst;

	if (x < 0 || x >= f->width || y < 0 || y >= f->height)
		return ;
	dst = f->img.addr + (y * f->img.line_len + x * (f->img.bpp / 8));
	*(unsigned int *)dst = color;
}

void	render(t_fractol *f)
{
	int		x;
	int		y;
	double	iter_smooth;
	int		color;

	y = 0;
	while (y < f->height)
	{
		x = 0;
		while (x < f->width)
		{
			iter_smooth = get_smooth_iter(f, x, y);
			color = get_color(f, iter_smooth);
			put_pixel(f, x, y, color);
			x++;
		}
		y++;
	}
	mlx_put_image_to_window(f->mlx, f->win, f->img.img, 0, 0);
}
