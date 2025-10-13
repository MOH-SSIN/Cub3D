/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_textures_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mez-zahi <mez-zahi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/08 15:59:24 by idahhan           #+#    #+#             */
/*   Updated: 2025/09/26 12:09:28 by mez-zahi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d_bonus.h"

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

void	free_textures(mlx_t *mlx, t_texture *tex, int count)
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
	if (data->map->walls.door)
	{
		if (!load_textures(data->w_mlx, &data->tex[4], data->map->walls.door))
			return (free_textures(data->w_mlx, data->tex, 4), 0);
	}
	return (1);
}

void	load_sprite_textures(t_data *cube)
{
	char	*str;
	char	*tmp2;
	int		i;

	i = 0;
	while (i < IMAGE_SPRITE)
	{
		str = ft_strdup("./bonus/sprite/");
		chek_eroor_load_sprit(cube, str);
		tmp2 = ft_itoa(i + 1);
		chek_eroor_load_sprit(cube, tmp2);
		str = ft_strjoin(str, tmp2);
		chek_eroor_load_sprit(cube, str);
		str = ft_strjoin(str, ".png");
		chek_eroor_load_sprit(cube, str);
		cube->texture->s_sprite[i] = ft_test(i, cube, AJOUTER, str);
		chek_eroor_load_sprit(cube, cube->texture->s_sprite[i]);
		i++;
	}
}

void	chek_eroor_load_sprit(t_data *data, void *chek)
{
	if (!chek)
	{
		printf("Error : load_sprite_textures\n");
		ft_free_cub3d (data);
		ft_test(0, NULL, FREYI, NULL);
		exit(0);
	}
}
