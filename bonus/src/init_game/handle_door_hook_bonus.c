/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_door_hook_bonus.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idahhan <idahhan@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/12 19:53:32 by idahhan           #+#    #+#             */
/*   Updated: 2025/09/26 12:20:27 by idahhan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d_bonus.h"

static void	fill_doors(t_data *data)
{
	int	i;
	int	j;
	int	door_index;

	door_index = 0;
	i = 0;
	while (i < data->map->height)
	{
		j = 0;
		while (j < (int)ft_strlen(data->map->map[i]))
		{
			if (data->map->map[i][j] == 'D')
			{
				data->doors[door_index].x = j;
				data->doors[door_index].y = i;
				data->doors[door_index].is_open = 0;
				door_index++;
			}
			j++;
		}
		i++;
	}
}

void	init_doors(t_data *data)
{
	int	i;
	int	j;

	data->door_count = 0;
	i = -1;
	while (++i < data->map->height)
	{
		j = -1;
		while (++j < (int)ft_strlen(data->map->map[i]))
			if (data->map->map[i][j] == 'D')
				data->door_count++;
	}
	data->doors = ft_malloc(sizeof(t_door) * data->door_count, AJOUTER);
	if (!data->doors)
	{
		ft_free_cub3d(data);
		terminate_mlx(data);
		exit(1);
	}
	fill_doors(data);
}

static double	door_distance_at_index(t_data *data, int i)
{
	double	door_center_x;
	double	door_center_y;

	door_center_x = (data->doors[i].x * TILE_SIZE) + (TILE_SIZE / 2);
	door_center_y = (data->doors[i].y * TILE_SIZE) + (TILE_SIZE / 2);
	return (distance(data->player.pos_x, data->player.pos_y, door_center_x,
			door_center_y));
}

static int	find_door_player_is_facing(t_data *data)
{
	double	check_x;
	double	check_y;
	int		i;
	double	dist;

	check_x = data->player.pos_x + cos(data->player.angle) * TILE_SIZE;
	check_y = data->player.pos_y + sin(data->player.angle) * TILE_SIZE;
	data->grid_door_x = (int)(check_x / TILE_SIZE);
	data->grid_door_y = (int)(check_y / TILE_SIZE);
	i = 0;
	while (i < data->door_count)
	{
		if (data->doors[i].x == data->grid_door_x
			&& data->doors[i].y == data->grid_door_y)
		{
			dist = door_distance_at_index(data, i);
			if (dist <= INTERACTION_DISTANCE)
				return (i);
		}
		i++;
	}
	return (-1);
}

void	handle_door_interaction(t_data *data)
{
	int	door_index;

	door_index = find_door_player_is_facing(data);
	if (door_index != -1)
		toggle_door(data, door_index);
}
