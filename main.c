/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hslim <hslim@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/18 17:34:15 by hslim             #+#    #+#             */
/*   Updated: 2026/01/18 22:13:13 by hslim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

// i have 2 prompts. 

// ./fractol Julia <real> <i>
// ./fractol Mandelbrot

int main (int argc, char **argv)
{
    t_fractal   fractal;
    if ((2 == argc && ftstrncmp(argv[1], "mandelbrot", 11) == 0)
        || (4 == argc && ftstrncmp(argv[1], "julia", 6) == 0))
    {
        fractal.name = argv[1];
        // PROMPT CORRECT KICK OFF THE APPLICAIN
        // function to kick off the connecitons hooks, data of my fracol
        fractal_init(&fractal);
        fractal_render(&fractal);
        mlx_loop(fractal.mlx_connection);
        return (0);
    }
    else 
    {    
        putsts_fd(ERROR_MESSAGE, STDERR_FILENO); //TODO
        exit(EXIT_FAILURE);
    }
        
}
