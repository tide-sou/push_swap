/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap_utils1.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tide-sou <tide-sou@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 18:45:30 by matduart          #+#    #+#             */
/*   Updated: 2026/12/18 05:22:23 by tide-sou         ###   ########.fr       */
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
	i = 0;
	while (op[i])
		i++;
	write(1, op, i);
	write(1, "\n", 1);
}

int	test_dups(t_stack **stack)
{
	t_stack	*head;
	t_stack	*next;

	head = *stack;
	if (head->next == NULL)
		return (0);
	while (head->next != NULL)
	{
		next = head->next;
		while (next != NULL)
		{
			if (head->content == next->content)
				return (1);
			next = next->next;
		}
		head = head->next;
	}
	return (0);
}
