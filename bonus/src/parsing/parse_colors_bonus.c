/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_colors_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idahhan <idahhan@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/28 18:15:27 by idahhan           #+#    #+#             */
/*   Updated: 2025/09/12 20:52:45 by idahhan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d_bonus.h"

static bool	is_valid_color_value(int color)
{
	return (color >= 0 && color <= 255);
}

static int	parse_rgb(char *rgb_str)
{
	char	**split;
	int		r;
	int		g;
	int		b;
	int		color;

	split = ft_split(rgb_str, ',');
	if (!split || !split[0] || !split[1] || !split[2])
		error_exit("Color must have exactly 3 values: R,G,B");
	r = ft_atoi(split[0]);
	g = ft_atoi(split[1]);
	b = ft_atoi(split[2]);
	if (!is_valid_color_value(r) || !is_valid_color_value(g)
		|| !is_valid_color_value(b))
		error_exit("Color values must be between 0 and 255");
	color = (r << 24) | (g << 16) | (b << 8) | 0xFF;
	return (color);
}

void	parse_colors(char *line, t_colors *colors)
{
	int		i;
	int		color;
	char	*rgb_start;
	char	*trimmed;

	trimmed = ft_strtrim(line, " \t\n");
	i = 1;
	while (trimmed[i] == ' ' || trimmed[i] == '\t')
		i++;
	rgb_start = trimmed + i;
	color = parse_rgb(rgb_start);
	if (trimmed[0] == 'F')
	{
		if (colors->floor != -1)
			error_exit("Duplicate floor color definition");
		colors->floor = color;
	}
	else if (trimmed[0] == 'C')
	{
		if (colors->ceiling != -1)
			error_exit("Duplicate ceiling color definition");
		colors->ceiling = color;
	}
}
