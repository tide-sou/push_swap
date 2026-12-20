/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap_utils1.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mateus <mateus@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 18:45:30 by matduart          #+#    #+#             */
/*   Updated: 2026/12/20 15:50:33 by mateus           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

t_stack	*last_node(t_stack **stack)
{
	t_stack	*lastnode;

	lastnode = *stack;
	while (lastnode->next)
	{
		lastnode = lastnode->next;
	}
	return (lastnode);
}

void	next_is_head(t_stack **to_take)
{
	t_stack	*take_next;

	take_next = (*to_take)->next;
	take_next->prev = NULL;
	*to_take = take_next;
}

void	prevnext_is_null(t_stack *node)
{
	t_stack	*prev;

	prev = node->prev;
	prev->next = NULL;
}

static void	print_op(char *op, t_data *data)
{
	int	length;

	length = 0;
	while (op[length])
		length++;
	if (!data->bench)
	{
		write(1, op, length);
		write(1, "\n", 1);
	}
}

void	action(char *op, t_data *data)
{
	int	i;
	int	j;

	i = 0;
	while (i < 11)
	{
		j = 0;
		while (op[j] && data->names[i][j] && op[j] == data->names[i][j])
			j++;
		if (!op[j] && !data->names[i][j])
		{
			data->n_ops[i]++;
			data->t_ops++;
			break ;
		}
		i++;
	}
	print_op(op, data);
}
