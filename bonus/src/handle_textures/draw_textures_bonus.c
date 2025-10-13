/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_textures_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idahhan <idahhan@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/09 19:59:27 by idahhan           #+#    #+#             */
/*   Updated: 2025/09/20 16:45:11 by idahhan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d_bonus.h"

t_texture	*get_wall_textures(t_data *data, int ray_index)
{
	t_ray	*ray;

	ray = &data->ray[ray_index];
	if (ray->hit_type == HIT_DOOR)
		return (&data->tex[4]);
	if (ray->was_hit_vertical)
	{
		if (ray->is_ray_facing_left)
			return (&data->tex[2]);
		else
			return (&data->tex[3]);
	}
	else
	{
		if (ray->is_ray_facing_up)
			return (&data->tex[0]);
		else
			return (&data->tex[1]);
	}
}

static int	clamp_tex_x(int tex_x, t_texture *texture, t_ray *ray)
{
	if (tex_x >= (int)texture->width)
		tex_x = texture->width - 1;
	if (tex_x < 0)
		tex_x = 0;
	if ((ray->was_hit_vertical && ray->is_ray_facing_left)
		|| (!ray->was_hit_vertical && ray->is_ray_facing_up))
		tex_x = texture->width - tex_x - 1;
	return (tex_x);
}

uint32_t	get_texture_pixel(t_texture *texture, int tex_x, int tex_y)
{
	int		pixel_index;
	uint8_t	r;
	uint8_t	g;
	uint8_t	b;
	uint8_t	a;

	if (tex_x < 0 || tex_x >= (int)texture->width || tex_y < 0
		|| tex_y >= (int)texture->height)
		return (0x0000FF);
	pixel_index = (tex_y * texture->width + tex_x) * 4;
	r = texture->img->pixels[pixel_index + 0];
	g = texture->img->pixels[pixel_index + 1];
	b = texture->img->pixels[pixel_index + 2];
	a = texture->img->pixels[pixel_index + 3];
	return ((r << 24) | (g << 16) | (b << 8) | a);
}

static t_texinfo	get_textured_coordinate(t_data *data, int ray_index,
		int wall_height)
{
	t_ray		*ray;
	t_texture	*texture;
	double		wall_hit;
	int			wall_top_pixel;
	t_texinfo	info;

	ray = &data->ray[ray_index];
	texture = get_wall_textures(data, ray_index);
	if (ray->was_hit_vertical)
		wall_hit = fmod(ray->wall_hit_y, TILE_SIZE);
	else
		wall_hit = fmod(ray->wall_hit_x, TILE_SIZE);
	wall_hit /= TILE_SIZE;
	info.tex_x = (int)(wall_hit * (double)texture->width);
	info.tex_x = clamp_tex_x(info.tex_x, texture, ray);
	info.tex_step = (double)texture->height / wall_height;
	info.tex_pos = 0.0;
	wall_top_pixel = (WIN_HEIGHT / 2) - (wall_height / 2);
	if (wall_top_pixel < 0)
		info.tex_pos = (double)(-wall_top_pixel)*info.tex_step;
	return (info);
}

void	draw_textured_wall(t_data *data, int ray_index,
		double corrected_distance, t_wall wall)
{
	t_texture	*texture;
	t_texinfo	info;
	int			y;
	int			tex_y;
	uint32_t	color;

	texture = get_wall_textures(data, ray_index);
	info = get_textured_coordinate(data, ray_index, wall.height);
	info.max_fog_distance = 8.0 * TILE_SIZE;
	info.final_color = 0;
	y = wall.top;
	while (y <= wall.bottom)
	{
		tex_y = (int)info.tex_pos;
		color = get_texture_pixel(texture, info.tex_x, tex_y);
		info.final_color = apply_fog_to_color(color, corrected_distance,
				info.max_fog_distance);
		mlx_put_pixel(data->w_img, ray_index, y, info.final_color);
		info.tex_pos += info.tex_step;
		y++;
	}
}
