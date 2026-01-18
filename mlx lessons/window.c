/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   window.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hslim <hslim@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/09 20:02:27 by hslim             #+#    #+#             */
/*   Updated: 2026/01/13 16:50:42 by hslim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "fractol.h"
#include "minilibx-linux/mlx.h"

#define MALLOC_ERROR	1
#define WIDTH			400
#define HEIGHT			400

int main (void)
{
	void	*mlx_connection;
	
	// POINTER RETURNED BY MLX_INIT FUNCTION
	mlx_connection = mlx_init();
	
	if (NULL == mlx_connection)
		return(MALLOC_ERROR);
		
	// Window is a malloced, mlx_new_window is gonna declare a window type window list.
	// STRUCT THAT WILL RETURN A NEW WINDOW.

	void	*mlx_window;
	
	mlx_window = mlx_new_window(mlx_connection,
								HEIGHT,
								WIDTH,
								"My Window");
	// destroy display, free mlx_connection, and retusn malloc error which is 1.
	if (NULL == mlx_window)
	{
		mlx_destroy_display(mlx_connection);
		free(mlx_connection); 
		return (MALLOC_ERROR);
	}
	// loop to keep the program alive, and actually see the screen. event loop
	// an event loop basically which keeps the app running and constant,
	// it checks for events, user input / user interaction with the window X mouse/keyboard.
	mlx_loop(mlx_connection);

	// howerever we cant reach the cleanup because of the loop. 
	// hewre we include the Events functions handling. 
	// must free alloced/ cleanup functions
	mlx_destroy_window(mlx_connection,mlx_window);
	mlx_destroy_display(mlx_connection);
	free(mlx_connection);

	//cc -Wall -Wextra -Werror window.c test_window.c \
  // -Lminilibx-linux -lmlx -L/usr/lib -lXext -lX11 -lm -lbsd -o test

}

