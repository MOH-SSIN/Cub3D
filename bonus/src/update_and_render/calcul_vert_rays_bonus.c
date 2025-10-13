/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   calcul_vert_rays_bonus.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idahhan <idahhan@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/14 18:10:53 by idahhan           #+#    #+#             */
/*   Updated: 2025/09/20 18:22:13 by idahhan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d_bonus.h"

static int	check_vert_collision(t_data *data, int strip_id,
		double next_v_touch_x, double next_v_touch_y)
{
	double	x_to_check;
	double	y_to_check;

	if (data->ray[strip_id].is_ray_facing_left)
		x_to_check = next_v_touch_x - 1;
	else
		x_to_check = next_v_touch_x;
	y_to_check = next_v_touch_y;
	if (is_wall(data, x_to_check, y_to_check))
	{
		data->ray[strip_id].vert_hit_type = HIT_WALL;
		data->ray[strip_id].vert_wall_hit_x = next_v_touch_x;
		data->ray[strip_id].vert_wall_hit_y = next_v_touch_y;
		data->ray[strip_id].found_vert_wall_hit = 1;
		return (1);
	}
	else if (is_door(data, x_to_check, y_to_check))
	{
		data->ray[strip_id].vert_hit_type = HIT_DOOR;
		data->ray[strip_id].vert_wall_hit_x = next_v_touch_x;
		data->ray[strip_id].vert_wall_hit_y = next_v_touch_y;
		data->ray[strip_id].found_vert_wall_hit = 1;
		return (1);
	}
	return (0);
}

void	increment_vert_steps(t_data *data, int strip_id)
{
	double	next_v_touch_x;
	double	next_v_touch_y;

	next_v_touch_x = data->ray[strip_id].xintercept;
	next_v_touch_y = data->ray[strip_id].yintercept;
	while (next_v_touch_x >= 0 && next_v_touch_x < data->cols * TILE_SIZE
		&& next_v_touch_y >= 0 && next_v_touch_y < data->rows * TILE_SIZE)
	{
		if (check_vert_collision(data, strip_id,
				next_v_touch_x, next_v_touch_y))
			break ;
		next_v_touch_x += data->ray[strip_id].xstep;
		next_v_touch_y += data->ray[strip_id].ystep;
	}
}

void	verticaltay(t_data *data, double rayangle, int strip_id)
{
	data->ray[strip_id].found_vert_wall_hit = 0;
	data->ray[strip_id].xintercept = floor(data->player.pos_x / TILE_SIZE)
		* TILE_SIZE;
	if (data->ray[strip_id].is_ray_facing_right)
		data->ray[strip_id].xintercept += TILE_SIZE;
	data->ray[strip_id].yintercept = data->player.pos_y
		+ (data->ray[strip_id].xintercept - data->player.pos_x) * tan(rayangle);
	data->ray[strip_id].xstep = TILE_SIZE;
	if (data->ray[strip_id].is_ray_facing_left)
		data->ray[strip_id].xstep *= -1;
	data->ray[strip_id].ystep = TILE_SIZE * tan(rayangle);
	if (data->ray[strip_id].is_ray_facing_up && data->ray[strip_id].ystep > 0)
		data->ray[strip_id].ystep *= -1;
	if (data->ray[strip_id].is_ray_facing_down && data->ray[strip_id].ystep < 0)
		data->ray[strip_id].ystep *= -1;
	increment_vert_steps(data, strip_id);
}
