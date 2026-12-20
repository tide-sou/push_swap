/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap_utils2.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tide-sou <tide-sou@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 16:53:43 by mateus            #+#    #+#             */
/*   Updated: 2026/12/20 10:58:31 by tide-sou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	free_all(t_data *data)
{
	t_stack	*next;
	t_stack	*node;

	node = data->a;
	while (node)
	{
		next = node->next;
		free(node);
		node = next;
	}
	data->a = NULL;
	node = data->b;
	while (node)
	{
		next = node->next;
		free(node);
		node = next;
	}
	data->b = NULL;
}

static int	flag_match(char *arg, char *flag)
{
	int	i;

	i = 0;
	while (arg[i] && flag[i] && arg[i] == flag[i])
		i++;
	return (!arg[i] && !flag[i]);
}

int	check_flag(char *arg)
{
	if (flag_match(arg, "--bench"))
		return (FLAG_BENCH);
	if (flag_match(arg, "--simple"))
		return (FLAG_SIMPLE);
	if (flag_match(arg, "--medium"))
		return (FLAG_MEDIUM);
	if (flag_match(arg, "--complex"))
		return (FLAG_COMPLEX);
	if (flag_match(arg, "--adaptive"))
		return (FLAG_ADAPTIVE);
	if (arg[0] == '-' && arg[1] == '-')
		return (FLAG_INVALID);
	return (FLAG_NOT_FOUND);
}

void	assign_index(t_stack *a)
{
	t_stack	*cur;
	t_stack	*other;
	int		rank;

	cur = a;
	while (cur)
	{
		rank = 0;
		other = a;
		while (other)
		{
			if (other->content < cur->content)
				rank++;
			other = other->next;
		}
		cur->index = rank;
		cur = cur->next;
	}
}

void	run_sort(t_data *data)
{
	if (data->disorder == 0)
	{
		if (data->bench)
			show_bench(data);
		return ;
	}
	if (data->algorithm == ALGORITHM_SIMPLE)
		selection_sort(data);
	if (data->algorithm == ALGORITHM_MEDIUM)
		bucket_sort(data);
	if (data->algorithm == ALGORITHM_COMPLEX)
		radix_sort(data);
	if (data->algorithm == ALGORITHM_ADAPTIVE)
	{
		if (data->disorder < 0.2)
			selection_sort(data);
		else if (data->disorder >= 0.2 && data->disorder < 0.5)
			bucket_sort(data);
		else if (data->disorder >= 0.5)
			radix_sort(data);
	}
	if (data->bench)
		show_bench(data);
}
