/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_textures_bonus.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idahhan <idahhan@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/28 18:15:31 by idahhan           #+#    #+#             */
/*   Updated: 2025/09/12 20:56:34 by idahhan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d_bonus.h"

static void	assign_textures(char **dir, char *content)
{
	int	i;

	i = 0;
	while (content[i] == ' ' || content[i] == '\t')
		i++;
	if (*dir)
		error_exit("Duplicate textures assignement");
	*dir = ft_strdup(&content[i]);
	if (!*dir)
		error_exit("Memory allocation failed");
}

void	parse_textures(char *textures_line, t_walls *textures)
{
	char	*trimmed;

	trimmed = ft_strtrim(textures_line, " \t\n");
	if (ft_strncmp(trimmed, "NO ", 3) == 0)
		assign_textures(&textures->north, trimmed + 3);
	else if (ft_strncmp(trimmed, "SO ", 3) == 0)
		assign_textures(&textures->south, trimmed + 3);
	else if (ft_strncmp(trimmed, "WE ", 3) == 0)
		assign_textures(&textures->west, trimmed + 3);
	else if (ft_strncmp(trimmed, "EA ", 3) == 0)
		assign_textures(&textures->east, trimmed + 3);
	else if (ft_strncmp(trimmed, "DO ", 3) == 0)
		assign_textures(&textures->door, trimmed + 3);
	else
		write(2, "invalid texture\n", 15);
}

static int	is_player_char(char c)
{
	return (c == 'N' || c == 'S' || c == 'E' || c == 'W');
}

static int	check_row(char *row, int is_border)
{
	int	len;
	int	j;

	len = ft_strlen(row);
	if (is_border)
	{
		j = 0;
		while (row[j])
		{
			if (row[j] != '1' && row[j] != ' ')
				return (0);
			j++;
		}
	}
	if (len > 0)
	{
		if (row[0] == '0' || is_player_char(row[0]))
			return (0);
		if (row[len - 1] == '0' || is_player_char(row[len - 1]))
			return (0);
	}
	return (1);
}

int	validate_map_structure(t_map_game *game)
{
	int	i;

	i = 0;
	while (i < game->height)
	{
		if (!check_row(game->map_copy[i], (i == 0 || i == game->height - 1)))
			return (0);
		i++;
	}
	return (1);
}
