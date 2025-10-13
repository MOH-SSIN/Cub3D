/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_walls_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idahhan <idahhan@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/07 16:14:30 by idahhan           #+#    #+#             */
/*   Updated: 2025/09/12 21:22:45 by idahhan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d_bonus.h"

static int	is_space_reachable(char **map, int y, int x, int height)
{
	int		directions[4][2];
	int		i;
	int		ny;
	int		nx;
	char	c;

	(1) && (i = -1, directions[0][0] = 0, directions[0][1] = 1);
	directions[1][0] = 0;
	directions[1][1] = -1;
	directions[2][0] = 1;
	directions[2][1] = 0;
	directions[3][0] = -1;
	directions[3][1] = 0;
	while (++i < 4)
	{
		ny = y + directions[i][0];
		nx = x + directions[i][1];
		if (ny >= 0 && ny < height && nx >= 0 && nx < (int)ft_strlen(map[ny]))
		{
			c = map[ny][nx];
			if (c == '0' || c == 'S' || c == 'N' || c == 'E' || c == 'W')
				return (1);
		}
	}
	return (0);
}

int	validate_spaces_unreachable(t_map_game *game)
{
	int	i;
	int	j;
	int	len;

	i = 0;
	while (i < game->height)
	{
		len = ft_strlen(game->map_copy[i]);
		j = 0;
		while (j < len)
		{
			if (game->map_copy[i][j] == ' ')
			{
				if (is_space_reachable(game->map_copy, i, j, game->height))
					return (0);
			}
			j++;
		}
		i++;
	}
	return (1);
}

int	flood_fill(t_map_game *game, int y, int x)
{
	char	**map;
	int		height;

	map = game->map_copy;
	height = game->height;
	if (y < 0 || y >= height || x < 0 || x >= (int)ft_strlen(map[y]))
		return (0);
	if (map[y][x] == '1' || map[y][x] == 'V')
		return (1);
	map[y][x] = 'V';
	if (!flood_fill(game, y, x + 1))
		return (0);
	if (!flood_fill(game, y, x - 1))
		return (0);
	if (!flood_fill(game, y + 1, x))
		return (0);
	if (!flood_fill(game, y - 1, x))
		return (0);
	return (1);
}
