/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_doors_1_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idahhan <idahhan@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/09 19:56:49 by idahhan           #+#    #+#             */
/*   Updated: 2025/09/25 13:50:06 by idahhan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d_bonus.h"

static int	validate_single_door(t_map_game *game, int y, int x)
{
	char	**map;
	int		horizontal_walls;
	int		vertical_walls;

	map = game->map_copy;
	if (x == 0 || x >= (int)ft_strlen(map[y]) - 1
		|| y == 0 || y >= game->height - 1)
		return (0);
	horizontal_walls = (map[y][x - 1] == '1' && map[y][x + 1] == '1');
	vertical_walls = (map[y - 1][x] == '1' && map[y + 1][x] == '1');
	if ((!horizontal_walls && !vertical_walls)
		|| (horizontal_walls && vertical_walls))
		return (0);
	return (1);
}

int	check_doors(t_map_game *game)
{
	int		i;
	int		j;
	char	c;

	i = 0;
	while (i < game->height)
	{
		j = 0;
		while (j < (int)ft_strlen(game->map_copy[i]))
		{
			c = game->map_copy[i][j];
			if (c == 'D')
			{
				if (!validate_single_door(game, i, j))
					return (0);
			}
			j++;
		}
		i++;
	}
	return (1);
}
