/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_game_2.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mez-zahi <mez-zahi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/14 10:34:12 by idahhan           #+#    #+#             */
/*   Updated: 2025/09/19 13:22:11 by mez-zahi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d.h"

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
	if (data->w_img)
		mlx_delete_image(data->w_mlx, data->w_img);
}
