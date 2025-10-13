/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_game_3_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mez-zahi <mez-zahi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/14 16:11:13 by idahhan           #+#    #+#             */
/*   Updated: 2025/09/26 12:10:47 by mez-zahi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d_bonus.h"

static mlx_image_t	*new_image(t_data *data, int width, int height)
{
	mlx_image_t	*img;

	img = mlx_new_image(data->w_mlx, width, height);
	if (img == NULL)
	{
		printf("Error\nfaild to new image\n");
		ft_free_cub3d(data);
		exit(0);
	}
	return (img);
}

void	init_vars(t_data *data)
{
	int	i;
	int	j;

	data->minimap.img = NULL;
	if (WIN_HEIGHT < WIN_WIDTH)
	{
		data->minimap.height = (WIN_HEIGHT / MINIMAP_SCALE) * SCALE_SIZE;
		data->minimap.width = (WIN_HEIGHT / MINIMAP_SCALE) * SCALE_SIZE;
	}
	else
	{
		data->minimap.height = (WIN_WIDTH / MINIMAP_SCALE) * SCALE_SIZE;
		data->minimap.width = (WIN_WIDTH / MINIMAP_SCALE) * SCALE_SIZE;
	}
	i = -1;
	while (++i < IMAGE_SPRITE)
		data->texture->s_sprite[i] = NULL;
	j = -1;
	while (++j < 4)
		if (data->tex[j].img)
			mlx_delete_image(data->w_mlx, data->tex[j].img);
	data->minimap.img = new_image(data, data->minimap.width,
			data->minimap.height);
}

void	move_mouse(double x_pos, double y_pos, void *arg)
{
	t_data	*data;
	double	x;
	double	y;

	data = (t_data *)arg;
	if (x_pos < 0)
		x_pos = 0;
	if (x_pos > WIN_WIDTH)
		x_pos = WIN_WIDTH;
	if (y_pos < 0)
		y_pos = 0;
	if (y_pos > WIN_HEIGHT)
		y_pos = WIN_HEIGHT;
	x = x_pos - (WIN_WIDTH / 2);
	data->player.angle += x * 0.001;
	y = y_pos - (WIN_HEIGHT / 2);
	data->player.pitch += y * 0.001;
	if (data->player.pitch > 1.1)
		data->player.pitch = 1.1;
	if (data->player.pitch < -0.5)
		data->player.pitch = -0.5;
	mlx_set_mouse_pos(data->w_mlx, WIN_WIDTH / 2, WIN_HEIGHT / 2);
}

mlx_texture_t	*ft_test(int i, t_data *data, int status, char *str)
{
	static t_free	*debut;
	t_free			*temp;

	if (status == AJOUTER)
	{
		data->texture->s_sprite[i] = mlx_load_png(str);
		if (!data->texture->s_sprite[i])
		{
			printf("Error \nSprite txtur encountered an error at index %d\n",
				i);
			return (NULL);
		}
		temp = add_new_free(data->texture->s_sprite[i]);
		if (!temp)
			return (NULL);
		add_fin_free(&debut, temp);
		return (data->texture->s_sprite[i]);
	}
	else
		return (ft_free_all(debut), NULL);
}
