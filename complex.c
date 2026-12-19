/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mateus <mateus@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 15:41:51 by mateus            #+#    #+#             */
/*   Updated: 2026/12/18 15:56:09 by mateus           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	get_max_bits(t_data *data)
{
	t_stack	*stack;
	int		max;
	int		bits;

	max = 0;
	bits = 1;
	stack = data->a;
	while (stack)
	{
		if (stack->index > max)
			max = stack->index;
		stack = stack->next;
	}
	while ((max >> 1) > 0)
	{
		max >>= 1;
		bits++;
	}
	return (bits);
}

static int	size_of_stack(t_data *data)
{
	int		i;
	t_stack	*a;

	a = data->a;
	i = 0;
	while (a)
	{
		i++;
		a = a->next;
	}
	return (i);
}

static void	radix_pass(t_data *data, int bit, int size)
{
	int	i;

	i = 0;
	while (i < size)
	{
		if (((data->a->index >> bit) & 1) == 0)
			action(pb(&data->a, &data->b), data);
		else
			action(ra(&data->a), data);
		i++;
	}
	while (data->b)
		action(pa(&data->b, &data->a), data);
}

void	radix_sort(t_data *data)
{
	int	bit;
	int	bits;
	int	size;

	assign_index(data->a);
	size = size_of_stack(data);
	if (size < 2)
		return ;
	bits = get_max_bits(data);
	bit = 0;
	while (bit < bits)
	{
		radix_pass(data, bit, size);
		bit++;
	}
}
