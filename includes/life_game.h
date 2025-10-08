/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   life_game.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alexandre <alexandre@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/25 18:38:20 by alexandre         #+#    #+#             */
/*   Updated: 2025/01/26 18:09:32 by alexandre        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef LIFE_GAME_H

# define LIFE_GAME_H

# include <stdio.h>
# include "../minilibx-linux/mlx.h"
# include "../libft/libft.h"
# include <unistd.h>

# define BLOCK 32
# define WIDTH 40
# define HEIGHT 30


typedef struct s_cells
{
	int	x;
	int	y;
	int	is_alive;
	int next_status;
	int	alive_neighbor;
}		t_cells;


typedef struct s_data
{
	void	*window;
	void	*mlx;
	void	*img_life;
	void	*img_dead;
	t_cells		*cells;
	int		game_status;
	int		nb_generation;
	float	speed;
}		t_data;

// hook.c
int	close_window(t_data *data);
int	key_press(int keycode, t_data *data);
int mouse_hook(int button, int x, int y, void *param);
int	update_generation(t_data *mlx);
// draw.c
int	draw_empty_map(t_data *mlx);
int update_life(int x, int y, t_data *mlx, int status);
void	update_maps(t_data *mlx);
// algo.c
void	update_status_cells(t_data *mlx);


#endif