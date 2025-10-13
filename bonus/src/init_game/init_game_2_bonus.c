/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_game_2_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idahhan <idahhan@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/14 16:01:09 by idahhan           #+#    #+#             */
/*   Updated: 2025/09/25 17:23:47 by idahhan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d_bonus.h"

void	init_tmap_2(t_data *data)
{
	data->map_2.layout = data->map->map;
	data->map_2.height = data->rows;
	data->map_2.width = data->cols;
}

void	image_to_window(t_data *data, mlx_image_t *img, int x, int y)
{
	int	res;

	res = mlx_image_to_window(data->w_mlx, img, x, y);
	if (res == -1)
	{
		printf("Error\nfaild to image to window\n");
		ft_free_cub3d(data);
		exit(0);
	}
}

void	ft_free_cub3d(t_data *data)
{
	mlx_close_window(data->w_mlx);
	terminate_mlx(data);
	ft_malloc(FREYI, FREYI);
}

void	terminate_mlx(t_data *data)
{
	free_textures(data->w_mlx, data->tex, 5);
	if (data->minimap.img)
		mlx_delete_image(data->w_mlx, data->minimap.img);
	if (data->w_img)
		mlx_delete_image(data->w_mlx, data->w_img);
}
