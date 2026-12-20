/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bucket_sort_utils2.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tide-sou <tide-sou@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 03:03:53 by tide-sou          #+#    #+#             */
/*   Updated: 2026/12/20 03:27:27 by tide-sou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	bring_bucket_top(t_data *data, int lo, int hi)
{
	int	size;
	int	first;
	int	last;

	size = size_of_stack(data);
	first = first_in_range(data->a, lo, hi);
	last = last_in_range(data->a, lo, hi);
	if (first <= size - last)
		rotate_a(data, first);
	else
		rotate_a(data, last - size);
}

static void	push_bucket(t_data *data, int lo, int hi)
{
	int	left;
	int	idx;

	left = hi - lo;
	while (left > 0)
	{
		bring_bucket_top(data, lo, hi);
		idx = data->a->index;
		action(pb(&data->a, &data->b), data);
		if (idx < lo + (hi - lo) / 2)
			action(rb(&data->b), data);
		left--;
	}
}

void	scatter_buckets(t_data *data, int size)
{
	int	lo;
	int	hi;
	int	total;

	total = size_of_stack(data);
	lo = 0;
	while (lo < total)
	{
		hi = lo + size;
		if (hi > total)
			hi = total;
		push_bucket(data, lo, hi);
		lo = hi;
	}
}

int	first_in_range(t_stack *a, int lo, int hi)
{
	int	pos;

	pos = 0;
	while (a)
	{
		if (a->index >= lo && a->index < hi)
			return (pos);
		pos++;
		a = a->next;
	}
	return (-1);
}

int	last_in_range(t_stack *a, int lo, int hi)
{
	int	pos;
	int	last;

	pos = 0;
	last = -1;
	while (a)
	{
		if (a->index >= lo && a->index < hi)
			last = pos;
		pos++;
		a = a->next;
	}
	return (last);
}
