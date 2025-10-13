/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_game_1_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idahhan <idahhan@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/28 10:27:34 by mez-zahi          #+#    #+#             */
/*   Updated: 2025/09/26 12:27:06 by idahhan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d_bonus.h"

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
	data->player.pitch = 0.0;
	data->player.vertical_velocity = 0.0;
	data->player.is_jumping = 0;
	data->player.jump_height = 0.0;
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

static void	mlx_funct(t_data *data)
{
	mlx_key_hook(data->w_mlx, key_hook, data);
	mlx_loop_hook(data->w_mlx, game_loop, data);
	mlx_cursor_hook(data->w_mlx, move_mouse, data);
	mlx_set_cursor_mode(data->w_mlx, MLX_MOUSE_DISABLED);
	mlx_loop(data->w_mlx);
	mlx_close_window(data->w_mlx);
	terminate_mlx(data);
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
		return (mlx_close_window(data->w_mlx),
			terminate_mlx(data), 1);
	data->texture = ft_malloc(sizeof(t_texture_2), AJOUTER);
	if (!data->texture)
		return (free_error("Failed to load textures", data), 1);
	init_vars(data);
	image_to_window(data, data->minimap.img, 0, 0);
	init_player(data);
	if (!init_textures(data))
		return (free_error("Failed to load textures", data), 1);
	init_doors(data);
	init_tmap_2(data);
	load_sprite_textures(data);
	mlx_funct(data);
	return (0);
}
