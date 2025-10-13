/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_malloc_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mez-zahi <mez-zahi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/28 10:27:50 by mez-zahi          #+#    #+#             */
/*   Updated: 2025/09/24 18:00:43 by mez-zahi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d_bonus.h"

void	ft_free_all(t_free *debut)
{
	t_free	*temp;
	t_free	*next;

	temp = debut;
	while (temp)
	{
		next = temp->next;
		free(temp->add);
		free(temp);
		temp = next;
	}
	debut = NULL;
}

void	add_fin_free(t_free **debut, t_free *new)
{
	t_free	*temp;

	if (!*debut)
	{
		*debut = new;
		return ;
	}
	temp = *debut;
	while (temp->next)
		temp = temp->next;
	temp->next = new;
}

t_free	*add_new_free(void *rest)
{
	t_free	*new;

	new = malloc(sizeof(t_free));
	if (!new)
		return (NULL);
	new->add = rest;
	new->next = NULL;
	return (new);
}

void	*ft_malloc(size_t size, int status)
{
	static t_free	*debut;
	t_free			*temp;
	void			*rest;

	(void)size;
	if (status == AJOUTER)
	{
		rest = malloc(size);
		if (!rest)
			return (NULL);
		temp = add_new_free(rest);
		if (!temp)
			return (NULL);
		add_fin_free(&debut, temp);
		return (rest);
	}
	else
		return (ft_free_all(debut), NULL);
}
