/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read_cub_file_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idahhan <idahhan@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/28 18:15:38 by idahhan           #+#    #+#             */
/*   Updated: 2025/09/25 14:40:00 by idahhan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d_bonus.h"

static void	finalize_map(t_map_game *config)
{
	config->map = ft_split(config->map_file, '\n');
	config->map_copy = ft_split(config->map_file, '\n');
	if (!config->map || !config->map_copy)
		error_exit("Failed to allocate map");
}

static void	handle_header(char *line, t_map_game *config, int *map_started,
		int *saw_separator)
{
	char	*tmp;

	if (is_texture_line(line))
		parse_textures(line, &config->walls);
	else if (is_color_line(line))
		parse_colors(line, &config->colors);
	else if (line[0] == '\n')
		*saw_separator = 1;
	else if (is_map_line(line))
	{
		if (!textures_done(&config->walls) || !colors_done(&config->colors))
			error_exit("Invalid file structure");
		*map_started = 1;
		tmp = config->map_file;
		config->map_file = ft_strjoin(tmp, line);
	}
	else
		error_exit("Invalid line before map");
}

static void	handle_map_line(char *line, t_map_game *config, int *gap_in_map)
{
	char	*tmp;

	if (line[0] == '\n')
		*gap_in_map = 1;
	else
	{
		if (*gap_in_map)
			error_exit("Empty line inside map is not allowed");
		tmp = config->map_file;
		config->map_file = ft_strjoin(tmp, line);
	}
}

void	read_cub_file(t_map_game *config)
{
	int		fd;
	char	*line;
	int		map_started;
	int		gap_in_map;
	int		saw_separator;

	(1) && (map_started = 0, saw_separator = 0, gap_in_map = 0);
	fd = open(config->filename, O_RDONLY);
	if (fd < 0)
		error_exit("File not found");
	line = get_next_line(fd);
	while (line)
	{
		if (!map_started)
			handle_header(line, config, &map_started, &saw_separator);
		else
			handle_map_line(line, config, &gap_in_map);
		line = get_next_line(fd);
	}
	close(fd);
	if (!config->map_file)
		error_exit("No map found");
	finalize_map(config);
}
