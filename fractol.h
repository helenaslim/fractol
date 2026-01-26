/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fractol.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hslim <hslim@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/17 11:27:34 by hslim             #+#    #+#             */
/*   Updated: 2026/01/26 21:11:22 by hslim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FRACTOL_H
# define FRACTOL_H

# include <stdlib.h>
# include <unistd.h>
# include <math.h>
# include "minilibx-linux/mlx.h"
# include <X11/X.h>
# include <X11/keysym.h>

# define WIDTH 600
# define HEIGHT 600
# define SCROLL_UP 4
# define SCROLL_DOWN 5

/* linux keycodes */
# define KEY_ESC 65307
# define KEY_LEFT 65361
# define KEY_UP 65362
# define KEY_RIGHT 65363
# define KEY_DOWN 65364
# define KEY_Z 122
# define KEY_X 120
# define KEY_A 97
# define KEY_S 115
# define KEY_D 100
# define KEY_F 102

typedef struct s_img
{
	void	*img;
	char	*addr;
	int		bpp;
	int		line_len;
	int		endian;
}	t_img;

typedef enum e_fractal_type
{
	FRACTAL_MANDELBROT,
	FRACTAL_JULIA,
	FRACTAL_UNIVERSE,
}	t_fractal_type;

// this is our main struct, our architecuteral idea/ 
// it represents our mlx pointers, window, image buffer, zoom/center
// fractal parameters. .... 
typedef struct s_fractol
{
	void			*mlx;
	void			*win;
	t_img			img;
	int				width;
	int				height;
	int				max_iter;
	double			zoom;
	double			center_re;
	double			center_im;
	t_fractal_type	type;
	double			julia_cr;
	double			julia_ci;
}	t_fractol;

/* init */
int		init_fractol(t_fractol *f, t_fractal_type type);

/* render */
void	render(t_fractol *f);

/* fractals – smooth iteration value */
double	get_smooth_iter(t_fractol *f, int x, int y);

/* events */
int		key_hook(int keycode, t_fractol *f);
int		mouse_hook(int button, int x, int y, t_fractol *f);
int		close_hook(t_fractol *f);

/* utils */
int		ft_strcmp(const char *s1, const char *s2);
double	ft_atof(const char *s);

#endif
