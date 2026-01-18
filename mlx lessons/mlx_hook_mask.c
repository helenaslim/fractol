/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mlx_hook_mask.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hslim <hslim@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/13 16:52:52 by hslim             #+#    #+#             */
/*   Updated: 2026/01/16 18:34:20 by hslim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"
#include "minilibx-linux/mlx.h"
#include <X11/X.h>

#define WIN_WIDTH 800
#define WIN_HEIGHT 600

typedef struct s_data
{
	void	*mlx_ptr;
	void	*win_ptr;
}			t_data;

int	 button_press(int button, int x, int y)
{
	if (button == 1)
		printf("LEFFT MOuse BUTTON PRESSED AT (%d, %d) \n", x, y);
	else if (button == 3)
		printf("RIghtt mouse button pressed at (%d, %d)\n", x, y);
	return (0);
}
int	main(void)
{
	t_data	data;

	data.mlx_ptr = mlx_init();
	data.win_ptr = mlx_new_window(data.mlx_ptr, WIN_WIDTH, WIN_HEIGHT,
			"MLX WINDOW");
	// MLX HOOK WHATR ARE WE DOING HERE ?
	//  HOOKING INTO EVENT.
	// mlx_loop (vars.mlx)
	//    --give vontrol to MLX the evnts run the program
	// so what are the events? functions? and data given to the functions ?
	//
	mlx_hook(data.win_ptr, ButtonPress, ButtonPressMask, &button_press, &data);
	mlx_loop(data.mlx_ptr);
	return (0);
	/*  For THIS window, data.win_ptr
		when x_event, the button press what event happend? (which button,
			x position, y position)
		x_mask buttonpressmask, which filter/subscription do u want delivered?
		Event Masks (like ButtonPressMask): Are filters that determine
		which types of events a program wants to listen for.
		By setting a specific mask, you're saying,
		"Notify me when this type of event happens."
		call THIS function, f // &button_press the function to call
		and pass it THIS data // param // what to pass to the functiyon.
		conclusion: for this window., i want the mouse button press events.
		and when they happen call the button_press and givbe it &data/
	*/
}
