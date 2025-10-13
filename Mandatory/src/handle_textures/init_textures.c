/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_textures.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idahhan <idahhan@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/08 15:59:24 by idahhan           #+#    #+#             */
/*   Updated: 2025/09/25 18:22:08 by idahhan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d.h"

static int	load_textures(mlx_t *mlx, t_texture *tex, char *path)
{
	tex->texture = mlx_load_png(path);
	if (!tex->texture)
		return (0);
	tex->img = mlx_texture_to_image(mlx, tex->texture);
	if (!tex->img)
	{
		mlx_delete_texture(tex->texture);
		return (0);
	}
	tex->width = tex->texture->width;
	tex->height = tex->texture->height;
	mlx_delete_texture(tex->texture);
	tex->texture = NULL;
	return (1);
}

static void	free_textures(mlx_t *mlx, t_texture *tex, int count)
{
	int	i;

	i = 0;
	while (i < count)
	{
		if (tex[i].img)
			mlx_delete_image(mlx, tex[i].img);
		tex[i].img = NULL;
		i++;
	}
}

int	init_textures(t_data *data)
{
	if (!load_textures(data->w_mlx, &data->tex[0], data->map->walls.north))
		return (0);
	if (!load_textures(data->w_mlx, &data->tex[1], data->map->walls.south))
		return (free_textures(data->w_mlx, data->tex, 1), 0);
	if (!load_textures(data->w_mlx, &data->tex[2], data->map->walls.west))
		return (free_textures(data->w_mlx, data->tex, 2), 0);
	if (!load_textures(data->w_mlx, &data->tex[3], data->map->walls.east))
		return (free_textures(data->w_mlx, data->tex, 3), 0);
	return (1);
}
