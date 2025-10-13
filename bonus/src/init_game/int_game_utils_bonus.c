/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   int_game_utils_bonus.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idahhan <idahhan@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/01 16:54:52 by mez-zahi          #+#    #+#             */
/*   Updated: 2025/09/25 17:40:21 by idahhan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d_bonus.h"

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

int	is_door(t_data *data, double x, double y)
{
	int	col;
	int	row;
	int	i;

	i = -1;
	if (x < 0 || y < 0 || x >= data->map->width * TILE_SIZE
		|| y >= data->map->height * TILE_SIZE)
		return (0);
	row = (int)(y / TILE_SIZE);
	col = (int)(x / TILE_SIZE);
	if (row < 0 || row >= data->map->height || col < 0
		|| col >= (int)ft_strlen(data->map->map[row]))
		return (0);
	if (data->map->map[row][col] == 'D')
	{
		while (++i < data->door_count)
		{
			if (data->doors[i].x == col && data->doors[i].y == row)
				return (!data->doors[i].is_open);
		}
		return (1);
	}
	return (0);
}

int	check_collision(t_data *data, double next_x, double next_y)
{
	double	radius;

	radius = P_RAD;
	if (!is_wall(data, next_x + radius, next_y + radius) && !is_wall(data,
			next_x - radius, next_y + radius) && !is_wall(data, next_x + radius,
			next_y - radius) && !is_wall(data, next_x - radius, next_y - radius)
		&& !is_door(data, next_x + radius, next_y + radius) && !is_door(data,
			next_x - radius, next_y + radius) && !is_door(data, next_x + radius,
			next_y - radius) && !is_door(data, next_x - radius, next_y
			- radius))
		return (0);
	return (1);
}

void	toggle_door(t_data *data, int door_index)
{
	t_door	*door;

	if (door_index < 0 || door_index >= data->door_count)
		return ;
	door = &data->doors[door_index];
	if (!door->is_open)
	{
		door->is_open = 1;
		data->map->map[door->y][door->x] = '0';
	}
}
