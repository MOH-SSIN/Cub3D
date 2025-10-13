/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_game_1.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mez-zahi <mez-zahi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/28 10:27:34 by mez-zahi          #+#    #+#             */
/*   Updated: 2025/09/26 12:16:49 by mez-zahi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d.h"

static void	init_player(t_data *data)
{
	data->rows = 0;
	while (data->map->map[data->rows])
		data->rows++;
	data->cols = ft_strlen(data->map->map[0]);
	data->player.rotation_dir = 0;
	data->player.move_dir = 0;
	data->player.side_dir = 0;
	data->player.pos_x = data->map->p_x * TILE_SIZE + (TILE_SIZE / 2);
	data->player.pos_y = data->map->p_y * TILE_SIZE + (TILE_SIZE / 2);
	data->player.angle = data->map->player_angle;
}

static int	init_window(t_data *data)
{
	data->w_mlx = mlx_init(WIN_WIDTH, WIN_HEIGHT, "cub3D", 0);
	if (!data->w_mlx)
		return (ft_putstr_fd("mlx_init failed\n", 2), 1);
	data->w_img = mlx_new_image(data->w_mlx, WIN_WIDTH, WIN_HEIGHT);
	if (!data->w_img)
	{
		mlx_close_window(data->w_mlx);
		return (ft_putstr_fd("mlx_new_image failed\n", 2), 1);
	}
	image_to_window(data, data->w_img, 0, 0);
	return (0);
}

static int	init_data_map(t_data *data, t_map_game *map)
{
	data->map = ft_malloc(sizeof(t_map_game), AJOUTER);
	if (!data->map)
		return (ft_putstr_fd("Memory allocation failed\n", 2), 1);
	if (map->map)
		data->map = map;
	else
		return (ft_putstr_fd("Map null\n", 2), 1);
	return (0);
}

void	init_vars(t_data *data)
{
	int	j;

	j = -1;
	while (++j < 3)
		if (data->tex[j].img)
			mlx_delete_image(data->w_mlx, data->tex[j].img);
}

int	init_game(t_map_game *map)
{
	t_data	*data;

	data = (t_data *)ft_malloc(sizeof(t_data), AJOUTER);
	if (!data)
		return (ft_putstr_fd("Memory allocation failed\n", 2), 1);
	if (init_window(data))
		return (1);
	if (init_data_map(data, map))
	{
		mlx_close_window(data->w_mlx);
		terminate_mlx(data);
		return (1);
	}
	init_vars(data);
	init_player(data);
	if (!init_textures(data))
		return (free_error("Failed to load textures", data), 1);
	mlx_key_hook(data->w_mlx, key_hook, data);
	mlx_loop_hook(data->w_mlx, game_loop, data);
	mlx_loop(data->w_mlx);
	mlx_close_window(data->w_mlx);
	terminate_mlx(data);
	return (0);
}
