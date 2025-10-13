/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   int_game_utils_1.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idahhan <idahhan@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/01 16:54:52 by mez-zahi          #+#    #+#             */
/*   Updated: 2025/09/12 20:44:36 by idahhan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d.h"

int	is_wall(t_data *data, double x, double y)
{
	int	col;
	int	row;

	if (x < 0 || y < 0 || x >= data->map->width * TILE_SIZE
		|| y >= data->map->height * TILE_SIZE)
		return (1);
	row = (int)(y / TILE_SIZE);
	col = (int)(x / TILE_SIZE);
	if (row < 0 || row >= data->map->height || col < 0
		|| col >= (int)ft_strlen(data->map->map[row]))
		return (1);
	if (data->map->map[row][col] == '1')
		return (1);
	return (0);
}

int	check_collision(t_data *data, double next_x, double next_y)
{
	double	radius;

	radius = P_RAD;
	if (!is_wall(data, next_x + radius, next_y + radius) && !is_wall(data,
			next_x - radius, next_y + radius) && !is_wall(data, next_x + radius,
			next_y - radius) && !is_wall(data, next_x - radius, next_y
			- radius))
		return (0);
	return (1);
}
