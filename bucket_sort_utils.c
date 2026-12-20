/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bucket_sort_utils.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tide-sou <tide-sou@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 01:10:43 by tide-sou          #+#    #+#             */
/*   Updated: 2026/12/20 03:27:32 by tide-sou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	rotate_a(t_data *data, int steps)
{
	while (steps > 0)
	{
		action(ra(&data->a), data);
		steps--;
	}
	while (steps < 0)
	{
		action(rra(&data->a), data);
		steps++;
	}
}

void	rotate_b(t_data *data, int steps)
{
	while (steps > 0)
	{
		action(rb(&data->b), data);
		steps--;
	}
	while (steps < 0)
	{
		action(rrb(&data->b), data);
		steps++;
	}
}

int	shortest_way(int pos, int size)
{
	if (pos <= size / 2)
		return (pos);
	return (pos - size);
}

int	position_of(t_stack *stack, int index)
{
	int	pos;

	pos = 0;
	while (stack)
	{
		if (stack->index == index)
			return (pos);
		pos++;
		stack = stack->next;
	}
	return (-1);
}

void	pull_back(t_data *data)
{
	int	size;
	int	pos;

	while (data->b)
	{
		size = size_of_stackb(data);
		pos = position_of(data->b, size - 1);
		rotate_b(data, shortest_way(pos, size));
		action(pa(&data->b, &data->a), data);
	}
}
