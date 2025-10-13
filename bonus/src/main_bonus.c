/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idahhan <idahhan@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/28 10:27:38 by mez-zahi          #+#    #+#             */
/*   Updated: 2025/09/25 13:49:26 by idahhan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "include/cub3d_bonus.h"

void	close_fds_except_std(void)
{
	int	fd;

	fd = 3;
	while (fd < 1024)
	{
		close(fd);
		fd++;
	}
}

void	error_exit(char *msg)
{
	printf("Error\n%s\n", msg);
	close_fds_except_std();
	exit(1);
}

void	initialization(t_map_game *config, char **av)
{
	config->filename = av[1];
	config->walls.north = NULL;
	config->walls.south = NULL;
	config->walls.west = NULL;
	config->walls.east = NULL;
	config->walls.door = NULL;
	config->colors.floor = -1;
	config->colors.ceiling = -1;
	config->map_file = NULL;
	config->height = 0;
	config->width = 0;
}

int	main(int ac, char **av)
{
	t_map_game	*map_jeu;

	if (ac != 2)
		error_exit("Usage : ./cub3d map.cub");
	map_jeu = ft_malloc(sizeof(t_map_game), AJOUTER);
	if (!map_jeu)
	{
		free(map_jeu);
		return (1);
	}
	initialization(map_jeu, av);
	check_map(map_jeu);
	init_game(map_jeu);
	ft_malloc(FREYI, FREYI);
}
