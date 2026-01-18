#ifndef FRACTOL_H
# define FRACTOL_H

#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <math.h>
#include "minilibx-linux/mlx.h"
#include <X11/X.h>
#include <X11/keysym.h>


#define ERROR_MESSAGE "Please enter \n\t\"./fractol Mandelbrot\" or \n\t\"./fractol julia <value_1> <value_2>\"\n"

#define WIDTH 800
#define HEIGHT 800

#define BLACK 0x000000 // REGB(0, 0, 0)
#define WHITE 0xFFFFFF // RGB (255, 255, 255)
#define RED 0xFF0000 // RGB (255, 0, 0)
#define GREEN 0x00FF00 // RGC (0, 255, 0)
#define BLUE 0x0000FF // RGB (0, 0, 255)

// PSYCHEDLIC COLOR 

#define MAGENTA_BURST 0xFF00FF // A VIBRANTE Magenta
#define LIME_SHOCK 0xCCFF00 // a blinding lime 
#define NEON_ORANGE 0xFF6600 // A BLAZING NEON ORANGE
#define PSYCHEDLIC_PURPLE 0x660066 // a deep purple 
#define AQUA_DREAM 0x33CCCC // A BRIGHT TURQUOISE
#define HOT_PINK 0xFF66B2 // HOOTTTT PINNNK 
#define ELECTRIC_BLUE 0x0066FF // RADIANTE 
#define LAVA_RED 0xFF3300 // Bright lava yumm

typedef struct s_img
{
    // pixel nuffer
    // valuse from mlx_get_data_Addr
    void *img_ptr;
    char *pixels_ptr;
    int  bpp;
    int  endian;
    int  line_len;
} t_img;

//FRACTOL ID mlx imag hooks
typedef struct s_fractal
{
    char *name;
    void *mlx_connection;
    void *mlx_window;
    //image 
    // pixel buffr
    t_img img;
    // hooks 
    double escpae_value;
    int     iterations_definitions;


} t_fractal;

typedef struct s_complex
{
    double x;
    double y;
} t_complex;


// typedef struct ENUM{
//     JULIA_SET;
//     MANDELBROT_SET
// } t_type;

// int check_set(char *str);
// int print_error();

// string utils 
int ftstrncmp(char *s1, char *s2, int n);
void putsts_fd(char *s, int fd);
//init

void fractal_init(t_fractal *fractal);
void data_init(t_fractal *fractal);

// render 
void fractal_render (t_fractal *fractal);
void handle_pixel(int x, int y, t_fractal *fractal);

// MATHS 

double scale(double unscaled_num, double new_min, double new_max, double old_min, double old_max);
t_complex sum_complex(t_complex z1, t_complex z2);
t_complex square_complex(t_complex z);

#endif
