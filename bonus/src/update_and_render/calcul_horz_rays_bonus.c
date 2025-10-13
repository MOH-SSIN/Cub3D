/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   calcul_horz_rays_bonus.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idahhan <idahhan@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/08 10:55:43 by mez-zahi          #+#    #+#             */
/*   Updated: 2025/09/20 18:21:42 by idahhan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d_bonus.h"

double	normaliz(double angle)
{
	angle = remainder(angle, TWO_PI);
	if (angle < 0)
		angle = TWO_PI + angle;
	return (angle);
}

static int	check_horz_collision(t_data *data, int strip_id,
		double next_h_touch_x, double next_h_touch_y)
{
	double	x_to_check;
	double	y_to_check;

	x_to_check = next_h_touch_x;
	if (data->ray[strip_id].is_ray_facing_up)
		y_to_check = next_h_touch_y - 1;
	else
		y_to_check = next_h_touch_y;
	if (is_wall(data, x_to_check, y_to_check))
	{
		data->ray[strip_id].horz_hit_type = HIT_WALL;
		data->ray[strip_id].horz_wall_hit_x = next_h_touch_x;
		data->ray[strip_id].horz_wall_hit_y = next_h_touch_y;
		data->ray[strip_id].found_horz_wall_hit = 1;
		return (1);
	}
	else if (is_door(data, x_to_check, y_to_check))
	{
		data->ray[strip_id].horz_hit_type = HIT_DOOR;
		data->ray[strip_id].horz_wall_hit_x = next_h_touch_x;
		data->ray[strip_id].horz_wall_hit_y = next_h_touch_y;
		data->ray[strip_id].found_horz_wall_hit = 1;
		return (1);
	}
	return (0);
}

void	increment_horiz_steps(t_data *data, int strip_id)
{
	double	next_h_touch_x;
	double	next_h_touch_y;

	next_h_touch_x = data->ray[strip_id].xintercept;
	next_h_touch_y = data->ray[strip_id].yintercept;
	while (next_h_touch_x >= 0 && next_h_touch_x < data->cols * TILE_SIZE
		&& next_h_touch_y >= 0 && next_h_touch_y < data->rows * TILE_SIZE)
	{
		if (check_horz_collision(data, strip_id,
				next_h_touch_x, next_h_touch_y))
			break ;
		next_h_touch_x += data->ray[strip_id].xstep;
		next_h_touch_y += data->ray[strip_id].ystep;
	}
}

void	horizontalray(t_data *data, double rayangle, int strip_id)
{
	data->ray[strip_id].found_horz_wall_hit = 0;
	data->ray[strip_id].yintercept = floor(data->player.pos_y / TILE_SIZE)
		* TILE_SIZE;
	if (data->ray[strip_id].is_ray_facing_down)
		data->ray[strip_id].yintercept += TILE_SIZE;
	data->ray[strip_id].xintercept = data->player.pos_x
		+ (data->ray[strip_id].yintercept - data->player.pos_y) / tan(rayangle);
	data->ray[strip_id].ystep = TILE_SIZE;
	if (data->ray[strip_id].is_ray_facing_up)
		data->ray[strip_id].ystep *= -1;
	data->ray[strip_id].xstep = TILE_SIZE / tan(rayangle);
	if (data->ray[strip_id].is_ray_facing_left && data->ray[strip_id].xstep > 0)
		data->ray[strip_id].xstep *= -1;
	if (data->ray[strip_id].is_ray_facing_right
		&& data->ray[strip_id].xstep < 0)
		data->ray[strip_id].xstep *= -1;
	increment_horiz_steps(data, strip_id);
}
