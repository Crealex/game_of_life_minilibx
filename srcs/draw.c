/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alexandre <alexandre@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/25 20:54:15 by alexandre         #+#    #+#             */
/*   Updated: 2025/01/25 22:58:43 by alexandre        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/life_game.h"

int	draw_empty_map(t_data *mlx)
{
	int x;
	int y;
	int i;

	x = 0;
	y = 0;
	i = 0;
	while (y < HEIGHT)
	{
		x = 0;
		while (x < WIDTH)
		{
			mlx->cells[i].x = x * BLOCK;
			mlx->cells[i].y = y * BLOCK;
			mlx->cells[i].is_alive = 0;
			mlx_put_image_to_window(mlx->mlx, mlx->window, mlx->img_dead, mlx->cells[i].x, mlx->cells[i].y);
			x++;
			i++;
		}
		y++;
	}
	mlx->cells[i].x = -1;
	mlx->cells[i].y = -1;
	return (1);
}

int update_life(int x, int y, t_data *mlx, int status)
{
	int block_x = x / BLOCK;
	int block_y = y / BLOCK;
	int index = block_y * WIDTH + block_x;

	if (block_x >= 0 && block_x < WIDTH && block_y >= 0 && block_y < HEIGHT)
	{
		if (status)
		{
			mlx_put_image_to_window(mlx->mlx, mlx->window, mlx->img_life,
				mlx->cells[index].x, mlx->cells[index].y);
			mlx->cells[index].is_alive = 1;
		}
		else
		{
			mlx_put_image_to_window(mlx->mlx, mlx->window, mlx->img_dead,
				mlx->cells[index].x, mlx->cells[index].y);
			mlx->cells[index].is_alive = 0;
		}
		return (1);
	}
	return (0);
}

void	update_maps(t_data *mlx)
{
	int i;

	i = 0;
	while (mlx->cells[i].x != -1 && mlx->cells[i].y != -1)
	{
		if (mlx->cells[i].next_status == 1)
		{
			mlx_put_image_to_window(mlx->mlx, mlx->window, mlx->img_life,
				mlx->cells[i].x, mlx->cells[i].y);
			mlx->cells[i].is_alive = 1;
		}
		else
		{
			mlx_put_image_to_window(mlx->mlx, mlx->window, mlx->img_dead,
				mlx->cells[i].x, mlx->cells[i].y);
			mlx->cells[i].is_alive = 0;
		}
		i++;
	}
}