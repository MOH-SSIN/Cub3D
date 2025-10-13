/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idahhan <idahhan@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/20 13:56:58 by idahhan           #+#    #+#             */
/*   Updated: 2025/09/09 19:55:15 by idahhan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d_bonus.h"

#ifndef BUFFER_SIZE
# define BUFFER_SIZE 5
#endif

char	*extract_line(char *remainder)
{
	int		i;
	char	*line;

	i = 0;
	while (remainder[i] && remainder[i] != '\n')
		i++;
	line = ft_malloc((i + 2) * sizeof(char), AJOUTER);
	if (!line)
		return (NULL);
	i = 0;
	while (remainder[i] && remainder[i] != '\n')
	{
		line[i] = remainder[i];
		i++;
	}
	if (remainder[i] == '\n')
		line[i++] = '\n';
	line[i] = '\0';
	return (line);
}

char	*save_remainder(char *remainder)
{
	int		i;
	int		j;
	char	*new_remainder;

	i = 0;
	while (remainder[i] && remainder[i] != '\n')
		i++;
	if (!remainder[i])
		return (NULL);
	new_remainder = ft_malloc(ft_strlen(remainder) - i, AJOUTER);
	if (!new_remainder)
		return (NULL);
	i++;
	j = 0;
	while (remainder[i])
		new_remainder[j++] = remainder[i++];
	new_remainder[j] = '\0';
	return (new_remainder);
}

char	*clear_remainder(char **remainder)
{
	*remainder = NULL;
	return (NULL);
}

int	read_file_update_remainder(int fd, char **remainder)
{
	int		bytes_read;
	char	*buffer;

	buffer = ft_malloc(BUFFER_SIZE + 1, AJOUTER);
	if (!buffer)
		return (0);
	bytes_read = read(fd, buffer, BUFFER_SIZE);
	while (bytes_read > 0)
	{
		buffer[bytes_read] = '\0';
		*remainder = ft_strjoin(*remainder, buffer);
		if (!*remainder)
			return (-1);
		if (ft_strchr(*remainder, '\n'))
			break ;
		bytes_read = read(fd, buffer, BUFFER_SIZE);
	}
	return (bytes_read);
}

char	*get_next_line(int fd)
{
	int			bytes_read;
	static char	*remainder;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0 || BUFFER_SIZE >= 2147483647)
		return (NULL);
	bytes_read = read_file_update_remainder(fd, &remainder);
	if (bytes_read < 0 || !remainder || *remainder == '\0')
		return (clear_remainder(&remainder));
	line = extract_line(remainder);
	remainder = save_remainder(remainder);
	return (line);
}
