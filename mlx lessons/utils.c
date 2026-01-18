/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hslim <hslim@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/09 20:02:12 by hslim             #+#    #+#             */
/*   Updated: 2026/01/09 20:02:13 by hslim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "fractol.h"
#include "minilibx-linux/mlx.h"

// int main ()
// {
//     printf("HELLO WORLD");
//     void *mlx_ptr;

//     // T_XVAR Struct
//     // this function creates a structure and returns the address of a struct
//     // that contains all the data/stuff 
//     // we need it in order to do our display.

//     // XVAR IS MALLOCED IN THE HEAP
//     /// WE HAVE INSIDE THE XVAR XOPENDISPLAY which is another struct containing the stuff to display.
//     // xopendisplay returns a pointer to display struct/ 
//     // to free the struct we use mlx_destroydisplay 
//     mlx_ptr = mlx_init();
//     if (NULL == mlx_ptr)
//         return (1);

//     mlx_destroy_display(mlx_ptr);
//     free(mlx_ptr);
//     // alora when we run the mlx_init function we are establishing a connection to 
//     // the server, and we are malloxking the struct and the display !!! watch out for leaks.
// }

// int print_error()
// {
//     printf("Error\n");
//     return(1);
// }
// int check_set(char *str)
// {
//     if (strcmp(str, "julia") == 0 || strcmp(str, "mandelbrot") == 0)
//         return (0);
//     else
//     {
//         printf("Usage: ./fractol <julia|mandelbrot\n");
//         return (1);
//     }
// }

