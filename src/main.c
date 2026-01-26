/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hslim <hslim@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/17 11:27:07 by hslim             #+#    #+#             */
/*   Updated: 2026/01/26 20:24:14 by hslim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

// why did we implement this ?
// because we are checking the parsing first, before going into the prgrm itself
// light, short, best practice used once.
// keeping it clean, with less errors and mixing.
// so we are basically parsing first, init seconf, apply config last.

typedef struct s_args
{
	t_fractal_type	type;
	double			jr;
	double			ji;
}	t_args;

static void	print_usage(void)
{
	write(1, "Usage:\n", 7);
	write(1, "  ./fractol mandelbrot\n", 24);
	write(1, "  ./fractol julia [re im]\n", 26);
	write(1, "  ./fractol universe\n", 21);
}

static int	parse_type(char *arg, t_fractal_type *type)
{
	if (ft_strcmp(arg, "mandelbrot") == 0)
		*type = FRACTAL_MANDELBROT;
	else if (ft_strcmp(arg, "julia") == 0)
		*type = FRACTAL_JULIA;
	else if (ft_strcmp(arg, "universe") == 0)
		*type = FRACTAL_UNIVERSE;
	else
		return (1);
	return (0);
}

static int	parse_args(int argc, char **argv, t_args *a)
{
	a->jr = -0.8;
	a->ji = 0.156;
	if (argc == 4 && ft_strcmp(argv[1], "julia") == 0)
	{
		a->type = FRACTAL_JULIA;
		a->jr = ft_atof(argv[2]);
		a->ji = ft_atof(argv[3]);
		return (0);
	}
	if (argc == 2)
	{
		if (parse_type(argv[1], &a->type) != 0)
		{
			print_usage();
			return (1);
		}
		return (0);
	}
	print_usage();
	return (1);
}

static void	setup_hooks(t_fractol *f)
{
	render(f);
	mlx_hook(f->win, KeyPress, KeyPressMask, key_hook, f);
	mlx_hook(f->win, DestroyNotify, StructureNotifyMask, close_hook, f);
	mlx_mouse_hook(f->win, mouse_hook, f);
}

int	main(int argc, char **argv)
{
	t_fractol	f;
	t_args		args;

	if (parse_args(argc, argv, &args) != 0)
		return (1);
	if (init_fractol(&f, args.type) != 0)
	{
		write(2, "Error: failed to init MLX/window.\n", 34);
		return (1);
	}
	if (args.type == FRACTAL_JULIA)
	{
		f.julia_cr = args.jr;
		f.julia_ci = args.ji;
	}
	setup_hooks(&f);
	mlx_loop(f.mlx);
	mlx_destroy_image(f.mlx, f.img.img);
	mlx_destroy_window(f.mlx, f.win);
	mlx_destroy_display(f.mlx);
	free(f.mlx);
	return (0);
}
