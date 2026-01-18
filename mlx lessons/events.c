/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   events.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hslim <hslim@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/13 16:01:14 by hslim             #+#    #+#             */
/*   Updated: 2026/01/14 17:44:00 by hslim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

// MLX_STRUCT 
/*
I store the data in a struct, 
because the handler function takes (void *)
pointer to data. 
*/

#include "minilibx-linux/mlx.h"
#include <X11/keysym.h>
#include "fractol.h"

#define MLX_ERROR 1
#define WINDOW_WIDTH 400
#define WINDOW_HEIGHT 400

typedef struct s_mlx_data
{
    void    *mlx_ptr;
    void    *win_ptr;
    /* data */
}t_mlx_data;

/*Handler function 
whenever we presss any key on the keyboard this function is launched. 
*/

/*keysym and keycode*/
// keycode is the hardware code sent by the keyboard for a keypress, 
// keysym is the abstract representation the symbol/

int handle_input(int keysym, t_mlx_data *data)
{
    if (keysym == XK_Escape)
    {
        printf("the %d key (ESC) has been pressed\n\n", keysym);
        mlx_destroy_window(data->mlx_ptr, data->win_ptr);
        mlx_destroy_display(data->mlx_ptr);
        free(data->mlx_ptr);
        exit(1);
    }
    printf("The key %d has been pressed\n\n", keysym);
    return (0);
}
int main ()
{
    t_mlx_data  data;
    
    data.mlx_ptr = mlx_init();
    if (data.mlx_ptr == NULL)
        return (MLX_ERROR);
    data.win_ptr = mlx_new_window(data.mlx_ptr,
                                WINDOW_WIDTH,
                                WINDOW_HEIGHT,
                                "My first window!");
    if (data.win_ptr == NULL)
    {
        mlx_destroy_display(data.mlx_ptr);
        free(data.mlx_ptr);
        return (MLX_ERROR);
    }
    
/*  HOOKS
mlx_key_hook (the window
            pointer to the function.  
            (MLX, when a key is pressed, 
            call handle_input and 
            give it the address of my struct)
            and the address of data)
*/
mlx_key_hook(data.win_ptr,
            handle_input, // CALLING ANOTHER FUNCTIUON 
            &data); // THE STRUCT WE HAVE DEFINED IN OUR MAIN , 

// 
mlx_loop(data.mlx_ptr);
}