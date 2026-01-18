/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hslim <hslim@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/18 20:42:24 by hslim             #+#    #+#             */
/*   Updated: 2026/01/18 22:18:07 by hslim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

// OPUT A PIXEL

static void my_pixel_put(int x, int y, t_img *img, int color)
{
    int offset;
    offset = (img->line_len * y) + (x * (img->bpp / 8));
    *(unsigned int *)(img->pixels_ptr + offset) = color;
}
void handle_pixel(int x, int y, t_fractal *fractal)
{
    t_complex z;
    t_complex c;
    int         i;
    int color;
    
    i = 0;
    // first ite
    z.x = 0.0;
    z.y = 0.0;
    
    //pixel coord x & y scalled to our madel need
    c.x = scale(x, -2, +2, 0, WIDTH);
    c.y = scale(y, -2, +2, 0, HEIGHT);

    // how many times we iterate z^2 + c to check if it exploded/ esacaped
    
    while (i < fractal->iterations_definitions)
    {
        // z= z^2 +c 
        z = sum_complex(square_complex(z), c);
        if ((z.x *z.x) + (z.y * z.y) > fractal->escpae_value)
        {
           
           color = scale(i, BLACK, WHITE, 0, fractal->iterations_definitions);
           my_pixel_put(x, y, &fractal->img, color);
           return ;
        }
        ++i;
    }
    my_pixel_put(x, y, &fractal->img, PSYCHEDLIC_PURPLE);
    // qwe are in mandelbrot set
}
void fractal_render (t_fractal *fractal)
{
    int x;
    int y;
    
    y = -1;
    while (++y < HEIGHT)
    {
        x = -1;
        while (++x < WIDTH)
        {
            handle_pixel(x, y, fractal);
        }
    }
    mlx_put_image_to_window(fractal->mlx_connection, fractal->mlx_window, fractal->img.img_ptr, 0, 0);
}
