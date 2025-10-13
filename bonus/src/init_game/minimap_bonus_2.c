/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap_bonus_2.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idahhan <idahhan@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/15 14:24:37 by mez-zahi          #+#    #+#             */
/*   Updated: 2025/09/25 15:39:26 by idahhan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d_bonus.h"

static int	check_bounds_and_draw(t_minimap minimap, t_index ind, int radius)
{
	int	center_x;
	int	center_y;

	center_x = minimap.width / 2;
	center_y = minimap.height / 2;
	if (pow(ind.j - center_x, 2) + pow(ind.i - center_y, 2) >= pow(radius, 2))
		return (0);
	return (1);
}

static void	get_world_coords(t_player player, t_minimap minimap,
				t_index ind, double *coords)
{
	int	center_x;
	int	center_y;

	center_x = minimap.width / 2;
	center_y = minimap.height / 2;
	coords[0] = player.pos_x + ((ind.j - center_x)
			* TILE_SIZE / (SCALE * SCALE_SIZE));
	coords[1] = player.pos_y + ((ind.i - center_y)
			* TILE_SIZE / (SCALE * SCALE_SIZE));
}

static void	draw_pixel_by_type(t_minimap minimap, t_index ind, char tile_type)
{
	if (tile_type == '1')
		mlx_put_pixel(minimap.img, ind.j, ind.i, GREY);
	else if (tile_type == 'D')
		mlx_put_pixel(minimap.img, ind.j, ind.i, 0x888888);
	else
		mlx_put_pixel(minimap.img, ind.j, ind.i, 0x000000);
}

int	wall_col_putpixel(t_minimap minimap, t_player player, t_map map,
		t_index ind)
{
	double	coords[2];
	int		map_coords[2];
	int		radius;

	radius = minimap.width / 2 - 16;
	if (!check_bounds_and_draw(minimap, ind, radius))
		return (1);
	get_world_coords(player, minimap, ind, coords);
	map_coords[0] = (int)(coords[0] / TILE_SIZE);
	map_coords[1] = (int)(coords[1] / TILE_SIZE);
	if (map_coords[1] < 0 || map_coords[0] < 0
		|| (size_t)map_coords[1] >= map.height
		|| (size_t)map_coords[0] >= map.width)
		mlx_put_pixel(minimap.img, ind.j, ind.i, SEMI_BLACK);
	else
		draw_pixel_by_type(minimap, ind,
			map.layout[map_coords[1]][map_coords[0]]);
	return (1);
}

int	set_walls(t_data *data)
{
	int	i;
	int	j;

	i = 0;
	while (i < data->minimap.height)
	{
		j = 0;
		while (j < data->minimap.width)
		{
			wall_col_putpixel(data->minimap, data->player, data->map_2,
				(t_index){j, i});
			j++;
		}
		i++;
	}
	return (1);
}
