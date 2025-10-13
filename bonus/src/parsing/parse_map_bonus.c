/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idahhan <idahhan@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/28 18:15:20 by idahhan           #+#    #+#             */
/*   Updated: 2025/09/25 18:23:39 by idahhan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d_bonus.h"

void	set_player_angle(t_map_game *game)
{
	if (game->player_direction == 'N')
		game->player_angle = NORTH;
	else if (game->player_direction == 'S')
		game->player_angle = SOUTH;
	else if (game->player_direction == 'E')
		game->player_angle = EAST;
	else if (game->player_direction == 'W')
		game->player_angle = WEST;
}

static int	check_caracters(t_map_game *game)
{
	int		i;
	int		j;
	char	c;

	i = 0;
	while (game->map_copy[i])
	{
		j = 0;
		while (game->map_copy[i][j])
		{
			c = game->map_copy[i][j];
			if (c != ' ' && c != '\t' && c != '1' && c != '0'
				&& c != 'N' && c != 'S' && c != 'E' && c != 'W' && c != 'D')
				return (0);
			j++;
		}
		if (j > game->width)
			game->width = j;
		i++;
	}
	game->height = i;
	return (1);
}

static int	check_player(t_map_game *game)
{
	int		i;
	int		j;
	int		count_player;
	char	c;

	i = -1;
	count_player = 0;
	while (game->map_copy[++i])
	{
		j = -1;
		while (game->map_copy[i][++j])
		{
			c = game->map_copy[i][j];
			if (c == 'N' || c == 'S' || c == 'E' || c == 'W')
			{
				count_player++;
				game->p_x = j;
				game->p_y = i;
				game->player_direction = c;
			}
		}
	}
	if (count_player != 1)
		return (0);
	return (1);
}

static int	is_map_closed(t_map_game *game)
{
	int	result;

	if (!validate_map_structure(game))
		return (0);
	if (!validate_spaces_unreachable(game))
		return (0);
	result = flood_fill(game, game->p_y, game->p_x);
	return (result);
}

void	parse_map(t_map_game *game)
{
	if (!check_caracters(game))
		error_exit("Invalid map characters");
	if (!check_player(game))
		error_exit("Invalid number of player");
	if (!check_doors(game))
		error_exit("Invalid door");
	if (!is_map_closed(game))
		error_exit("Map is not closed");
	set_player_angle(game);
}
