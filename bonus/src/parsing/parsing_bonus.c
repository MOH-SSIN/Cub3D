/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idahhan <idahhan@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/20 15:00:54 by idahhan           #+#    #+#             */
/*   Updated: 2025/09/20 11:40:10 by idahhan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d_bonus.h"

void	check_file(char *file)
{
	size_t	len;

	len = ft_strlen(file);
	if (file[len - 1] != 'b' || file[len - 2] != 'u' || file[len - 3] != 'c'
		|| file[len - 4] != '.')
		error_exit("file not valid");
}

void	pad_map(char ***map_ptr, t_map_game *game)
{
	char	**map;
	int		i;
	int		j;
	int		len;
	char	*new_row;

	map = *map_ptr;
	i = -1;
	while (map[++i])
	{
		len = ft_strlen(map[i]);
		if (len < game->width)
		{
			new_row = ft_malloc(game->width + 1, AJOUTER);
			if (!new_row)
				return ;
			ft_strcpy(new_row, map[i]);
			j = len - 1;
			while (++j < game->width)
				new_row[j] = ' ';
			new_row[game->width] = '\0';
			map[i] = new_row;
		}
	}
}

void	check_map(t_map_game *config)
{
	check_file(config->filename);
	read_cub_file(config);
	parse_map(config);
	pad_map(&config->map, config);
}
