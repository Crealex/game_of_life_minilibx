/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hook.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alexandre <alexandre@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/25 19:02:57 by alexandre         #+#    #+#             */
/*   Updated: 2025/01/26 18:23:27 by alexandre        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/life_game.h"

int	close_window(t_data *data)
{
	mlx_destroy_window(data->mlx, data->window);
	exit(0);
	return (0);
}

int	key_press(int keycode, t_data *data)
{
	//printf("keucode :%d\n", keycode);
	if (keycode == 65307)
	{
		mlx_destroy_window(data->mlx, data->window);
		exit(0);
	}
	else if (keycode == 114)
	{
		draw_empty_map(data);
		data->nb_generation = 0;
	}
	else if (keycode == 32)
	{
		if (data->game_status == 0)
		{
			data->game_status = 1;
		}
		else
		{
			data->game_status = 0;
		}
	}
	if (keycode == 65363) // droite
	{
		if (data->speed > 0.1)
			data->speed -= 0.1;
		else
			printf("max value\n");
	}
	else if (keycode == 65361) // gauche
	{
		if (data->speed < 1)
			data->speed += 0.1;
		else
			printf("min value\n");
	}

	return (0);
}

int mouse_hook(int button, int x, int y, void *param)
{
    t_data *data = (t_data *)param;

	if (button == 1)
		update_life(x, y, data, 1);
	else if (button == 3)
	{
		update_life(x, y, data, 0);
	}


    return (0);
}

int	update_generation(t_data *mlx)
{
	if (mlx->game_status == 1)
	{
		ft_printf("speed : %lf\n", mlx->speed);
		usleep(1000000 * mlx->speed);
		update_status_cells(mlx);
		update_maps(mlx);
		mlx->nb_generation++;
		printf("Generation : %d\n", mlx->nb_generation);
	}
	return (1);
};