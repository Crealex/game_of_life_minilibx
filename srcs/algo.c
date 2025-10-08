/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   algo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alexandre <alexandre@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/25 22:14:31 by alexandre         #+#    #+#             */
/*   Updated: 2025/01/26 14:06:38 by alexandre        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/life_game.h"

int neighbor_alive_counter(t_data *mlx, int x, int y)
{
    int neighbors = 0;
    int block_x = x / BLOCK;
    int block_y = y / BLOCK;
    int offsets[8][2] = {
        {-1, -1}, {0, -1}, {1, -1},
        {-1, 0},          {1, 0},
        {-1, 1},  {0, 1}, {1, 1}
    };

    for (int i = 0; i < 8; i++)
    {
        int check_x = block_x + offsets[i][0];
        int check_y = block_y + offsets[i][1];
        if (check_x >= 0 && check_x < WIDTH && check_y >= 0 && check_y < HEIGHT)
        {
            int index = check_y * WIDTH + check_x;
            if (mlx->cells[index].is_alive)
                neighbors++;
        }
    }
    return (neighbors);
}

/* int simulation_loop(t_data *mlx)
{
    static clock_t last_update = 0;
    clock_t current = clock();

    if (mlx->game_status == 1 && (current - last_update) > CLOCKS_PER_SEC)
    {
        update_status_cells(mlx);
        update_maps(mlx);
        last_update = current;
    }
    return (0);
} */

void	update_status_cells(t_data *mlx)
{
	int i;

	i = 0;
	while (mlx->cells[i].x != -1 && mlx->cells[i].y != -1)
	{
		mlx->cells[i].alive_neighbor = neighbor_alive_counter(mlx, mlx->cells[i].x, mlx->cells[i].y);
		if (mlx->cells[i].is_alive)
		{
			if (mlx->cells[i].alive_neighbor != 2
				&& mlx->cells[i].alive_neighbor != 3)
				mlx->cells[i].next_status = 0;
			else
				mlx->cells[i].next_status = 1;
		}
		else
		{
			if (mlx->cells[i].alive_neighbor != 3)
				mlx->cells[i].next_status = 0;
			else
				mlx->cells[i].next_status = 1;
		}
		i++;
	}
}



