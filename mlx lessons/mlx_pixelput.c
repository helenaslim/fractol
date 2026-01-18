/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mlx_pixelput.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hslim <hslim@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/13 19:39:09 by hslim             #+#    #+#             */
/*   Updated: 2026/01/17 20:51:31 by hslim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minilibx-linux/mlx.h"
#include "fractol.h"
#include <X11/keysym.h>

#define MALLOC_ERROR 1
#define SIDE_LEN 800
#define X 50
#define Y 50

typedef struct s_img
{
    void    *img_ptr;
    char    *img_pixels_ptr;
    int     bpp;
    int     endian;
    int     line_len;
} t_img;

typedef struct s_data
{
    void    *mlx;
    void    *win;
    t_img   img;
}   t_data;

// int main ()
// {
//     void *mlx = mlx_init();
//     void *win = mlx_new_window(mlx, 640, 480, "PIxel put");

//     mlx_pixel_put(mlx, win, 320, 240, 0xFFFFFF);
//     mlx_loop(mlx);
//     return (0);
// }

void my_pixel_put(t_img *img, int x, int y, int color)
{
    int offset;
    offset = (img->line_len * y) + (x * (img->bpp / 8));
    *(unsigned int *)(offset + img->img_pixels_ptr) = color;
    
    // (unsifned int *) = 4 bytes
    // offset + img_pixel_pt = an address
    // alora together we get the color multiplited by 4 bytes
    // -> pointer to one pixel. // * address and write there.
    // color - put a color value into those 4 bytes. 

    // basiclly we are writing a color into a memory at the corrct pixel location.
}
void color_screen (t_data *data, int color)
{
    int x;
    int y;

    y = 0; 
    while (y < SIDE_LEN)
    {
        x = 0;
        while (x < SIDE_LEN)
        {
            my_pixel_put(&data->img, x, y, color);
            x++;
        }
        y++;
    }

    // aha important note we are modyging the memory not showing the image yetr
}

// void color_screen(t_data *data, int color)
// {
//     my_pixel_put (&data->img, X, Y, color); // AT THE SPECIFIC Y AND X
// }
int f(int keysym, t_data *data)
{
    if (keysym == XK_r)
        color_screen(data, 0xff0000); // red
    else if (keysym == XK_g)
        color_screen(data, 0xff00); // green
    else if (keysym == XK_b)
        color_screen(data, 0xff); // blue
    else if (keysym == XK_Escape)
        return (1);
    mlx_put_image_to_window(data->mlx, data->win, data->img.img_ptr, 0, 0);
    return (0);
}

int main ()
{
    t_data data;

    data.mlx = mlx_init();
    data.win = mlx_new_window(data.mlx, SIDE_LEN, SIDE_LEN, "WINDOW");
    data.img.img_ptr = mlx_new_image(data.mlx, SIDE_LEN, SIDE_LEN);
    data.img.img_pixels_ptr = mlx_get_data_addr(data.img.img_ptr, &data.img.bpp, &data.img.line_len, &data.img.endian);
    printf("Line_len %d <-> SIDE_LEN %d\n" "bpp %d\n" "endian %d\n", data.img.line_len, SIDE_LEN, data.img.bpp , data.img.endian);
    
    mlx_key_hook(data.win, f, &data);
    mlx_loop(data.mlx);
    return (0);
    
}
