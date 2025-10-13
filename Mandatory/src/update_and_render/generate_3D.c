/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   generate_3D.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idahhan <idahhan@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/08 15:26:51 by mez-zahi          #+#    #+#             */
/*   Updated: 2025/09/21 12:32:08 by idahhan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d.h"

double	distance(double x1, double y1, double x2, double y2)
{
	return (sqrt((x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1)));
}

uint32_t	apply_fog_to_color(uint32_t original_color, double distance,
		double max_distance)
{
	int		r;
	int		g;
	int		b;
	int		a;
	double	fog_factor;

	r = (original_color >> 24) & 0xFF;
	g = (original_color >> 16) & 0xFF;
	b = (original_color >> 8) & 0xFF;
	a = original_color & 0xFF;
	fog_factor = 1.0 - (distance / max_distance);
	if (fog_factor < 0.1)
		fog_factor = 0.1;
	r = (int)(r * fog_factor);
	g = (int)(g * fog_factor);
	b = (int)(b * fog_factor);
	return ((r << 24) | (g << 16) | (b << 8) | a);
}

static void	draw_ceiling_floor(t_data *data, int x, t_wall wall)
{
	int	y;

	y = 0;
	while (y < wall.top)
	{
		mlx_put_pixel(data->w_img, x, y, data->map->colors.ceiling);
		y++;
	}
	y = wall.bottom + 1;
	while (y < WIN_HEIGHT)
	{
		mlx_put_pixel(data->w_img, x, y, data->map->colors.floor);
		y++;
	}
}

void	generate_3d_projection(t_data *data)
{
	int		i;
	double	corrected_distance;
	double	dist_proj_plane;
	t_wall	wall;

	dist_proj_plane = (WIN_WIDTH / 2.0) / tan(FOV_ANGLE / 2.0);
	i = 0;
	while (i < RAY_TOTAL)
	{
		corrected_distance = data->ray[i].distance
			* cos(data->player.angle - data->ray[i].ray_angle);
		if (corrected_distance <= 0.000001)
			corrected_distance = 0.000001;
		wall.height = (TILE_SIZE / corrected_distance) * dist_proj_plane;
		wall.top = (WIN_HEIGHT / 2) - (wall.height / 2);
		wall.bottom = (WIN_HEIGHT / 2) + (wall.height / 2);
		if (wall.top < 0)
			wall.top = 0;
		if (wall.bottom >= WIN_HEIGHT)
			wall.bottom = WIN_HEIGHT - 1;
		draw_ceiling_floor(data, i, wall);
		draw_textured_wall(data, i, corrected_distance, wall);
		i++;
	}
}
