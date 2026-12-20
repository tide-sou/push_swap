/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tide-sou <tide-sou@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 20:02:20 by tide-sou          #+#    #+#             */
/*   Updated: 2026/12/20 03:27:17 by tide-sou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	size_of_stackb(t_data *data)
{
	int		i;
	t_stack	*a;

	a = data->b;
	i = 0;
	while (a)
	{
		i++;
		a = a->next;
	}
	return (i);
}

int	size_of_stack(t_data *data)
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

static int	number_of_buckets(int total)
{
	int	root;
	int	num;

	root = 1;
	while ((root + 1) * (root + 1) <= total)
		root++;
	num = root * 2 / 5;
	if (num < 1)
		num = 1;
	return (num);
}

void	bucket_sort(t_data *data)
{
	int	total;
	int	buckets;
	int	size;

	total = size_of_stack(data);
	if (total < 2)
		return ;
	assign_index(data->a);
	buckets = number_of_buckets(total);
	size = (total + buckets - 1) / buckets;
	scatter_buckets(data, size);
	pull_back(data);
}
