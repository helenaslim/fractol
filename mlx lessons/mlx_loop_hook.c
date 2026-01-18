/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mlx_loop_hook.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hslim <hslim@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/13 19:17:45 by hslim             #+#    #+#             */
/*   Updated: 2026/01/13 19:33:25 by hslim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"
#include "minilibx-linux/mlx.h"
#include <X11/X.h>


typedef struct sdata{
    void *mlx;
    void *win;
    int  color;
} tdata;

int f(int keysym)
{
    printf("PRESSED %d \n", keysym);
    sleep(1);
    return (1);
}
int changecolor(tdata *data)
{
    mlx_string_put(data->mlx, data->win, 150, 150, data->color, "COlor changing windwo!");
    
    if (data->color == 0xFF0000) // RED
        data->color = 0x00FF00; // change to green 
    else if (data->color == 0x00FF00) // its green
        data->color = 0x0000FF; // change to blue
    else 
        data->color = 0xFF0000; // go back to red.
    return (0);
}

int main ()
{
    tdata data;

    data.mlx = mlx_init();
    data.win = mlx_new_window(data.mlx,
            400,
            400,
            "SAMPKE WINDOW!");
    data.color = 0xFF0000; // START WITH RED
    
    mlx_key_hook(data.win,
                f,
            &data);
    
    mlx_loop_hook(data.mlx,
                changecolor,
                &data);
// changing colors, change on the space pressed
// key_hook, the key you re;ease the f (function) will be triggered
// triggered when no event is being called/ its a constant color.
// when pressed a key. you stop the program and launch the funciton f
// cool stuff
    
mlx_loop(data.mlx);
return (0);
}


