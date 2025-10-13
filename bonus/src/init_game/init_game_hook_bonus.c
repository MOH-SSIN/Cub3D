/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_game_hook_bonus.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mez-zahi <mez-zahi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/28 11:16:09 by mez-zahi          #+#    #+#             */
/*   Updated: 2025/09/26 12:07:57 by mez-zahi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d_bonus.h"

void	close_game(t_data *data)
{
	ft_free_cub3d(data);
	exit(0);
}

void	key_hook_release(mlx_key_data_t keydata, t_data *data)
{
	if (keydata.key == MLX_KEY_W && keydata.action == MLX_RELEASE)
		data->player.move_dir = 0;
	if (keydata.key == MLX_KEY_S && keydata.action == MLX_RELEASE)
		data->player.move_dir = 0;
	if (keydata.key == MLX_KEY_LEFT && keydata.action == MLX_RELEASE)
		data->player.rotation_dir = 0;
	if (keydata.key == MLX_KEY_RIGHT && keydata.action == MLX_RELEASE)
		data->player.rotation_dir = 0;
	if (keydata.key == MLX_KEY_A && keydata.action == MLX_RELEASE)
		data->player.side_dir = 0;
	if (keydata.key == MLX_KEY_D && keydata.action == MLX_RELEASE)
		data->player.side_dir = 0;
}

void	hook_bonus(t_data *data, mlx_key_data_t keydata)
{
	if (keydata.key == MLX_KEY_R)
	{
		if (!data->texture->animt)
		{
			data->texture->fram = 50;
			data->texture->mode = 1;
			data->texture->animt = 1;
		}
	}
	if (keydata.key == MLX_KEY_SPACE && !data->player.is_jumping)
	{
		data->player.is_jumping = 1;
		data->player.vertical_velocity = 10.0;
	}
	if (keydata.key == MLX_KEY_E && keydata.action == MLX_PRESS)
		handle_door_interaction(data);
}

void	key_hook(mlx_key_data_t keydata, void *param)
{
	t_data	*data;

	data = (t_data *)param;
	if (keydata.action == MLX_RELEASE)
	{
		key_hook_release(keydata, data);
		return ;
	}
	if (keydata.key == MLX_KEY_ESCAPE)
		close_game(data);
	if (keydata.key == MLX_KEY_W)
		data->player.move_dir = 1;
	if (keydata.key == MLX_KEY_S)
		data->player.move_dir = -1;
	if (keydata.key == MLX_KEY_RIGHT)
		data->player.rotation_dir = 1;
	if (keydata.key == MLX_KEY_LEFT)
		data->player.rotation_dir = -1;
	if (keydata.key == MLX_KEY_D)
		data->player.side_dir = 1;
	if (keydata.key == MLX_KEY_A)
		data->player.side_dir = -1;
	hook_bonus(data, keydata);
}
