/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   castrays_bonus.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idahhan <idahhan@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/08 10:49:38 by mez-zahi          #+#    #+#             */
/*   Updated: 2025/09/20 18:25:46 by idahhan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d_bonus.h"

void	checkrayfacing(double rayangle, t_data *data, int strip_id)
{
	data->ray[strip_id].is_ray_facing_down = rayangle > 0 && rayangle < PI;
	data->ray[strip_id].is_ray_facing_up = \
		!data->ray[strip_id].is_ray_facing_down;
	data->ray[strip_id].is_ray_facing_right = rayangle < 0.5 * PI
		|| rayangle > 1.5 * PI;
	data->ray[strip_id].is_ray_facing_left = \
		!data->ray[strip_id].is_ray_facing_right;
}

void	set_distance(t_data *data, double horz_hit_distance,
		double vert_hit_distance, int strip_id)
{
	if (vert_hit_distance < horz_hit_distance)
	{
		data->ray[strip_id].distance = vert_hit_distance;
		data->ray[strip_id].wall_hit_x = data->ray[strip_id].vert_wall_hit_x;
		data->ray[strip_id].wall_hit_y = data->ray[strip_id].vert_wall_hit_y;
		data->ray[strip_id].was_hit_vertical = 1;
		data->ray[strip_id].hit_type = data->ray[strip_id].vert_hit_type;
	}
	else
	{
		data->ray[strip_id].distance = horz_hit_distance;
		data->ray[strip_id].wall_hit_x = data->ray[strip_id].horz_wall_hit_x;
		data->ray[strip_id].wall_hit_y = data->ray[strip_id].horz_wall_hit_y;
		data->ray[strip_id].was_hit_vertical = 0;
		data->ray[strip_id].hit_type = data->ray[strip_id].horz_hit_type;
	}
}

void	dist_calculn(t_data *data, double rayangle, int strip_id)
{
	double	horz_hit_distance;
	double	vert_hit_distance;

	if (data->ray[strip_id].found_horz_wall_hit)
		horz_hit_distance = distance(data->player.pos_x, data->player.pos_y,
				data->ray[strip_id].horz_wall_hit_x,
				data->ray[strip_id].horz_wall_hit_y);
	else
		horz_hit_distance = INT_MAX;
	if (data->ray[strip_id].found_vert_wall_hit)
		vert_hit_distance = distance(data->player.pos_x, data->player.pos_y,
				data->ray[strip_id].vert_wall_hit_x,
				data->ray[strip_id].vert_wall_hit_y);
	else
		vert_hit_distance = INT_MAX;
	set_distance(data, horz_hit_distance, vert_hit_distance, strip_id);
	data->ray[strip_id].ray_angle = rayangle;
}

void	castray(double rayangle, t_data *data, int strip_id)
{
	rayangle = normaliz(rayangle);
	checkrayfacing(rayangle, data, strip_id);
	horizontalray(data, rayangle, strip_id);
	verticaltay(data, rayangle, strip_id);
	dist_calculn(data, rayangle, strip_id);
}

int	castallrays(t_data *data)
{
	double	ray_angle;
	int		strip_id;

	ray_angle = data->player.angle - (FOV_ANGLE / 2);
	strip_id = 0;
	while (strip_id < RAY_TOTAL)
	{
		castray(ray_angle, data, strip_id);
		ray_angle += FOV_ANGLE / RAY_TOTAL;
		strip_id++;
	}
	return (0);
}
