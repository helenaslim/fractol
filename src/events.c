/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   events.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hslim <hslim@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/17 11:27:58 by hslim             #+#    #+#             */
/*   Updated: 2026/01/26 20:24:14 by hslim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

int	close_hook(t_fractol *f)
{
	if (f->img.img != NULL)
		mlx_destroy_image(f->mlx, f->img.img);
	if (f->win != NULL)
		mlx_destroy_window(f->mlx, f->win);
	if (f->mlx != NULL)
	{
		mlx_destroy_display(f->mlx);
		free(f->mlx);
	}
	exit(0);
	return (0);
}

static int	handle_move_and_zoom(int keycode, t_fractol *f)
{
	double	step;

	step = 0.25 / f->zoom;
	if (keycode == KEY_LEFT)
		f->center_re -= step;
	else if (keycode == KEY_RIGHT)
		f->center_re += step;
	else if (keycode == KEY_UP)
		f->center_im -= step;
	else if (keycode == KEY_DOWN)
		f->center_im += step;
	else if (keycode == KEY_Z)
		f->zoom *= 1.3;
	else if (keycode == KEY_X)
		f->zoom *= 0.8;
	else
		return (0);
	return (1);
}

static int	handle_julia_keys(int keycode, t_fractol *f)
{
	if (f->type != FRACTAL_JULIA)
		return (0);
	if (keycode == KEY_A)
		f->julia_cr -= 0.01;
	else if (keycode == KEY_S)
		f->julia_cr += 0.01;
	else if (keycode == KEY_D)
		f->julia_ci -= 0.01;
	else if (keycode == KEY_F)
		f->julia_ci += 0.01;
	else
		return (0);
	return (1);
}

int	key_hook(int keycode, t_fractol *f)
{
	int	handled;

	if (keycode == KEY_ESC)
		close_hook(f);
	handled = 0;
	if (handle_move_and_zoom(keycode, f))
		handled = 1;
	else if (handle_julia_keys(keycode, f))
		handled = 1;
	if (!handled)
		return (0);
	if (f->zoom < 0.05)
		f->zoom = 0.05;
	if (f->zoom > 1000000000.0)
		f->zoom = 1000000000.0;
	render(f);
	return (0);
}

int	mouse_hook(int button, int x, int y, t_fractol *f)
{
	double	c_before[2];
	double	scale_before;
	double	scale_after;
	double	zoom_factor;

	if (button != SCROLL_UP && button != SCROLL_DOWN)
		return (0);
	if (button == SCROLL_UP)
		zoom_factor = 1.3;
	else
		zoom_factor = 0.8;
	scale_before = 4.0 / (double)f->width / f->zoom;
	c_before[0] = f->center_re + (x - f->width / 2.0) * scale_before;
	c_before[1] = f->center_im + (y - f->height / 2.0) * scale_before;
	f->zoom *= zoom_factor;
	if (f->zoom < 0.05)
		f->zoom = 0.05;
	if (f->zoom > 1000000000.0)
		f->zoom = 1000000000.0;
	scale_after = 4.0 / (double)f->width / f->zoom;
	f->center_re = c_before[0] - (x - f->width / 2.0) * scale_after;
	f->center_im = c_before[1] - (y - f->height / 2.0) * scale_after;
	render(f);
	return (0);
}
