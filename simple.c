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

static int	stack_size(t_stack *stack)
{
	int	size;

	size = 0;
	while (stack)
	{
		size++;
		stack = stack->next;
	}
	return (size);
}

static int	out_of_order(t_stack *node)
{
	return (node && node->next && node->content > node->next->content);
}

static void	bubble_pass(t_data *data, int comparisons)
{
	while (comparisons > 0)
	{
		if (out_of_order(data->a))
			action(sa(&data->a), data);
		action(ra(&data->a), data);
		comparisons--;
	}
}

static void	restore_rotation(t_data *data, int rotations)
{
	while (rotations > 0)
	{
		action(rra(&data->a), data);
		rotations--;
	}
}

void	bubble(t_data *data)
{
	int		size;
	int		pass;
	int		comparisons;

	size = stack_size(data->a);
	pass = 0;
	while (pass < size - 1)
	{
		comparisons = size - pass - 1;
		bubble_pass(data, comparisons);
		restore_rotation(data, comparisons);
		pass++;
	}
}
