/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idahhan <idahhan@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/01 13:21:27 by idahhan           #+#    #+#             */
/*   Updated: 2025/09/12 20:54:21 by idahhan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d_bonus.h"

int	textures_done(t_walls *t)
{
	return (t->north && t->south && t->west && t->east);
}

int	colors_done(t_colors *c)
{
	return (c->floor != -1 && c->ceiling != -1);
}
