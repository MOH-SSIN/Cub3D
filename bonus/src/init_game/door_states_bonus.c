/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   door_states_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idahhan <idahhan@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/15 12:56:12 by mez-zahi          #+#    #+#             */
/*   Updated: 2025/09/25 18:04:38 by idahhan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d_bonus.h"

void	close_door(t_data *data, int door_index)
{
	t_door	*door;

	if (door_index < 0 || door_index >= data->door_count)
		return ;
	door = &data->doors[door_index];
	if (door->is_open)
	{
		door->is_open = 0;
		data->map->map[door->y][door->x] = 'D';
	}
}

void	update_door_states(t_data *data)
{
	double	door_center_x;
	double	door_center_y;
	double	dist;
	int		i;

	i = 0;
	while (i < data->door_count)
	{
		if (data->doors[i].is_open)
		{
			door_center_x = (data->doors[i].x * TILE_SIZE) + (TILE_SIZE / 2);
			door_center_y = (data->doors[i].y * TILE_SIZE) + (TILE_SIZE / 2);
			dist = distance(data->player.pos_x, data->player.pos_y,
					door_center_x, door_center_y);
			if (dist > INTERACTION_DISTANCE)
				close_door(data, i);
		}
		i++;
	}
}
