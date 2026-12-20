/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mateus <mateus@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 15:10:16 by matduart          #+#    #+#             */
/*   Updated: 2026/12/19 18:33:11 by mateus           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	is_sorted(t_stack *node)
{
	while (node && node->next)
	{
		if (node->content > node->next->content)
			return (0);
		node = node->next;
	}
	return (1);
}

static int	min_position(t_stack *node)
{
	int		pos;
	int		best;
	long	min;

	pos = 0;
	best = 0;
	min = node->content;
	while (node)
	{
		if (node->content < min)
		{
			min = node->content;
			best = pos;
		}
		pos++;
		node = node->next;
	}
	return (best);
}

void	selection_sort(t_data *data)
{
	int	pos;

	while (!is_sorted(data->a))
	{
		pos = min_position(data->a);
		rotate_a(data, shortest_way(pos, size_of_stack(data)));
		action(pb(&data->a, &data->b), data);
	}
	while (data->b)
		action(pa(&data->b, &data->a), data);
}
