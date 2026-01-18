/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   event.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hslim <hslim@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/09 20:01:42 by hslim             #+#    #+#             */
/*   Updated: 2026/01/09 20:54:08 by hslim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"
#include "minilibx-linux/mlx.h"

// MLX STRUCT

#define MLX_ERROR		1
#define WINDOW_WIDTH	400
#define WINDOW_HEIGHT	400

typedef struct s_mlx_data
{
    void	*mlx_ptr;
	void	*win_ptr;
}				t_mlx_data;

int main (void)
{
	t_mlx_data	data;
	
	data.mlx_ptr = mlx_init();
	if (data.mlx_ptr == NULL)
		return (MLX_ERROR);
	data.win_ptr = mlx_new_window(data.mlx_ptr,
								WINDOW_HEIGHT,
								WINDOW_WIDTH,
								"My first Window!");
	if (data.mlx_ptr == NULL)
	{
		mlx_destroy_display(data.mlx_ptr);
		free(data.mlx_ptr);
		return (MLX_ERROR);
	}
	
	// HOOKS
	// 
}