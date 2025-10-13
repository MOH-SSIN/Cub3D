/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap_bonus_3.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mez-zahi <mez-zahi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/15 14:48:45 by mez-zahi          #+#    #+#             */
/*   Updated: 2025/09/24 18:03:24 by mez-zahi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d_bonus.h"

int	reset_minimap(mlx_image_t *img, t_circle c, size_t height, size_t width)
{
	size_t	i;
	size_t	j;

	i = 0;
	while ((size_t)i < height)
	{
		j = 0;
		while ((size_t)j < width)
		{
			if (pow(j - c.x, 2) + pow(i - c.y, 2) < pow(width / 2, 2))
				mlx_put_pixel(img, j, i, 0x009300888);
			j++;
		}
		i++;
	}
	return (0);
}

int	draw_circle_2(t_circle circle, mlx_image_t *image)
{
	int	x;
	int	y;

	if (!image)
		return (0);
	x = circle.x - circle.radius;
	while (x < circle.x + circle.radius)
	{
		y = circle.y - circle.radius;
		while (y < circle.y + circle.radius)
		{
			if ((pow(x - circle.x, 2) + pow(y - circle.y, 2))
				< pow(circle.radius, 2))
			{
				if (x >= 0 && y >= 0 && x < (int)image->width
					&& y < (int)image->height)
					mlx_put_pixel(image, x, y, circle.color);
			}
			y++;
		}
		x++;
	}
	return (1);
}

int	draw_line_2(t_line line, mlx_image_t *image)
{
	float	dx;
	float	dy;
	double	steps;

	dx = fabs(line.p1.x - line.p2.x);
	dy = fabs(line.p1.y - line.p2.y);
	if (dx == 0)
		dx = 1;
	if (dy == 0)
		dy = 1;
	steps = fabs(dy);
	if (dx > dy)
		steps = fabs(dx);
	put_pixels_line(image, line, steps);
	return (1);
}

int	border_minimap(mlx_image_t *img, t_circle c, size_t height, size_t width)
{
	int	i;
	int	j;

	i = 0;
	while ((size_t)i < height)
	{
		j = 0;
		while ((size_t)j < width)
		{
			if (pow(j - c.x, 2) + pow(i - c.y, 2) >= pow(width / 2 - 16, 2)
				&& pow(j - c.x, 2) + pow(i - c.y, 2) < pow(width / 2 - 8,
					2))
				mlx_put_pixel(img, j, i, 0x0000990);
			if (pow(j - c.x, 2) + pow(i - c.y, 2) >= pow(width / 2 - 8, 2))
				mlx_put_pixel(img, j, i, 0);
			j++;
		}
		i++;
	}
	return (1);
}
