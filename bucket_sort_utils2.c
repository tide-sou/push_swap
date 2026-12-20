/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bucket_sort_utils2.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tide-sou <tide-sou@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 03:03:53 by tide-sou          #+#    #+#             */
/*   Updated: 2026/12/20 17:55:37 by tide-sou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	bring_bucket_top(t_data *data, int lo, int hi)
{
	rotate_a(data, first_in_range(data->a, lo, hi));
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
