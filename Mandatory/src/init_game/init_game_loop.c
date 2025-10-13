/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_game_loop.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idahhan <idahhan@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/31 17:12:14 by mez-zahi          #+#    #+#             */
/*   Updated: 2025/09/14 10:12:29 by idahhan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d.h"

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

void	game_loop(void *data_void)
{
	t_data	*data;

	data = (t_data *)data_void;
	move_player(data);
	castallrays(data);
	generate_3d_projection(data);
}
