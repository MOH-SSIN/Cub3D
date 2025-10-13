/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_game_loop_bonus.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idahhan <idahhan@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/31 17:12:14 by mez-zahi          #+#    #+#             */
/*   Updated: 2025/09/25 18:23:08 by idahhan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d_bonus.h"

void	move_player(t_data *data)
{
	double	move_step;
	double	new_x;
	double	new_y;

	data->player.angle += data->player.rotation_dir * PLAYER_TURN_RATE;
	move_step = data->player.move_dir * PLAYER_MOVE_SPEED;
	new_x = data->player.pos_x + cos(data->player.angle) * move_step;
	new_y = data->player.pos_y + sin(data->player.angle) * move_step;
	if (!check_collision(data, new_x, data->player.pos_y))
		data->player.pos_x = new_x;
	if (!check_collision(data, data->player.pos_x, new_y))
		data->player.pos_y = new_y;
	move_step = data->player.side_dir * PLAYER_MOVE_SPEED;
	new_x = data->player.pos_x + cos(data->player.angle + M_PI / 2) * move_step;
	new_y = data->player.pos_y + sin(data->player.angle + M_PI / 2) * move_step;
	if (!check_collision(data, new_x, data->player.pos_y))
		data->player.pos_x = new_x;
	if (!check_collision(data, data->player.pos_x, new_y))
		data->player.pos_y = new_y;
}

void	aid_animation_sprite(t_data *cub)
{
	if (cub->texture->mode == 0)
	{
		cub->texture->fram++;
		if (cub->texture->fram > 49)
			cub->texture->fram = 10;
	}
	else
	{
		cub->texture->fram++;
		if (cub->texture->fram >= MAX_FRAMES)
		{
			cub->texture->mode = 0;
			cub->texture->fram = 10;
			cub->texture->animt = 0;
		}
	}
}

void	animation_sprite(t_data *cub)
{
	static int	i;

	if (!cub || !cub->w_mlx || !cub->texture || !cub->texture->s_sprite[0])
		return ;
	if (cub->texture->fram < 0 || cub->texture->fram >= MAX_FRAMES)
		cub->texture->fram = 0;
	if (i % 1 == 0)
	{
		if (cub->texture->tp)
			mlx_delete_image(cub->w_mlx, cub->texture->tp);
		cub->texture->tp = mlx_texture_to_image(cub->w_mlx,
				cub->texture->s_sprite[cub->texture->fram]);
		if (!cub->texture->tp)
			return ;
		mlx_resize_image(cub->texture->tp, WIN_WIDTH, WIN_HEIGHT);
		mlx_image_to_window(cub->w_mlx, cub->texture->tp, 0, 0);
		aid_animation_sprite(cub);
	}
	i++;
}

void	update_jump_physics(t_data *data)
{
	const double	gravity = -0.8;
	const double	max_jump = 50.0;

	if (!data->player.is_jumping)
		return ;
	data->player.vertical_velocity += gravity;
	data->player.jump_height += data->player.vertical_velocity;
	if (data->player.jump_height <= 0.0)
	{
		data->player.jump_height = 0.0;
		data->player.vertical_velocity = 0.0;
		data->player.is_jumping = 0;
	}
	if (data->player.jump_height > max_jump)
		data->player.jump_height = max_jump;
}

void	game_loop(void *data_void)
{
	t_data	*data;

	data = (t_data *)data_void;
	move_player(data);
	update_door_states(data);
	update_jump_physics(data);
	castallrays(data);
	generate_3d_projection(data);
	draw_minimap(data);
	animation_sprite(data);
}
