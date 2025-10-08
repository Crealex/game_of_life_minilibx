/* *et
CV************************************************************************* */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alexandre <alexandre@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/25 18:38:05 by alexandre         #+#    #+#             */
/*   Updated: 2025/01/26 18:15:33 by alexandre        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/life_game.h"

int main(int argc, char **argv)
{
	t_data mlx;
	int		width;
	int	heigth;
	(void)argc;
	(void)argv;

	mlx.mlx = mlx_init();
	mlx.window = mlx_new_window(mlx.mlx, (WIDTH * BLOCK), (HEIGHT * BLOCK + 50), "life_game");
	mlx.img_life =  mlx_xpm_file_to_image(mlx.mlx, "./assets/life.xpm", &width, &heigth);
	mlx.img_dead =  mlx_xpm_file_to_image(mlx.mlx, "./assets/dead.xpm", &width, &heigth);
	mlx.cells = malloc(sizeof(t_cells) * ((HEIGHT * WIDTH) + 1));
	mlx.game_status = 0;
	mlx.nb_generation = 0;
	mlx.speed = 0.5;
	draw_empty_map(&mlx);
	
	printf("test\n");
	mlx_hook(mlx.window, 2, 1L << 0, key_press, &mlx);
	mlx_hook(mlx.window, 17, 1L << 17, close_window, &mlx);
	mlx_loop_hook(mlx.mlx, update_generation, &mlx);
	mlx_mouse_hook(mlx.window, mouse_hook, &mlx);
	mlx_loop(mlx.mlx);
}
