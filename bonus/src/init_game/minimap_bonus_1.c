/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap_bonus_1.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mez-zahi <mez-zahi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/15 12:41:07 by mez-zahi          #+#    #+#             */
/*   Updated: 2025/09/25 10:37:18 by mez-zahi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d_bonus.h"

void	put_pixels_line(mlx_image_t *image, t_line line, double steps)
{
	int		i;
	float	x;
	float	y;
	float	xinc;
	float	yinc;

	xinc = (line.p2.x - line.p1.x) / steps;
	yinc = (line.p2.y - line.p1.y) / steps;
	x = line.p1.x;
	y = line.p1.y;
	i = 0;
	while (i <= steps && x < image->width && y < image->height)
	{
		if (x < image->width && x >= 0 && y >= 0 && y < image->height)
			mlx_put_pixel(image, x, y, line.color -= 2);
		x += xinc;
		y += yinc;
		i++;
	}
}

t_circle	new_circle(int x, int y, int radius, int color)
{
	t_circle	circle;

	circle.x = x;
	circle.y = y;
	circle.radius = radius;
	circle.color = color;
	return (circle);
}

t_point	new_point(double x, double y)
{
	t_point	p;

	p.x = x;
	p.y = y;
	return (p);
}

t_line	new_line(t_point p1, t_point p2, int color)
{
	t_line	line;

	line.p1.x = p1.x;
	line.p1.y = p1.y;
	line.p2.x = p2.x;
	line.p2.y = p2.y;
	line.color = color;
	return (line);
}

int	draw_minimap(t_data *data)
{
	t_circle	c;
	mlx_image_t	*img;
	t_player	player;
	t_line		line;

	if (!data || (void *)data->minimap.img == NULL)
		return (printf("Something went wrong!"), 0);
	player = data->player;
	img = data->minimap.img;
	c = new_circle(data->minimap.width / 2,
			data->minimap.height / 2, 4, 0xFFFFFFFF);
	reset_minimap(img, c, data->minimap.height, data->minimap.width);
	set_walls(data);
	draw_circle_2(c, img);
	line = new_line(
			new_point(data->minimap.width / 2,
				data->minimap.height / 2),
			new_point(
				data->minimap.width / 2 + (cos(player.angle) * 1.5
					* SCALE_SIZE) * SCALE, data->minimap.height / 2
				+ (sin(player.angle) * 1.5 * SCALE_SIZE) * SCALE),
			WHITE);
	draw_line_2(line, img);
	border_minimap(img, c, data->minimap.height, data->minimap.width);
	return (1);
}
