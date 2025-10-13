/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   type_line_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idahhan <idahhan@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/20 18:06:33 by idahhan           #+#    #+#             */
/*   Updated: 2025/09/12 21:00:03 by idahhan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d_bonus.h"

int	is_texture_line(char *line)
{
	int	i;

	i = 0;
	while (line[i] == ' ' || line[i] == '\t')
		i++;
	return (!ft_strncmp(line + i, "NO ", 3) || !ft_strncmp(line + i, "SO ", 3)
		|| !ft_strncmp(line + i, "WE ", 3) || !ft_strncmp(line + i, "EA ", 3)
		|| !ft_strncmp(line + i, "DO ", 3));
}

int	is_color_line(char *line)
{
	int	i;

	i = 0;
	while (line[i] == ' ' || line[i] == '\t')
		i++;
	return (!ft_strncmp(line + i, "F ", 2) || !ft_strncmp(line + i, "C ", 2));
}

int	is_map_line(char *line)
{
	int	i;
	int	has_content;

	i = 0;
	has_content = 0;
	while (line[i] == ' ' || line[i] == '\t')
		i++;
	while (line[i] && line[i] != '\n')
	{
		if (line[i] == '1' || line[i] == '0' || line[i] == ' '
			|| line[i] == 'N' || line[i] == 'S' || line[i] == 'W'
			|| line[i] == 'E' || line[i] == 'D')
		{
			if (line[i] != ' ')
				has_content = 1;
		}
		else
			return (0);
		i++;
	}
	return (has_content);
}
