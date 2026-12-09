/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mateus <mateus@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 18:45:30 by matduart          #+#    #+#             */
/*   Updated: 2026/12/09 16:42:54 by mateus           ###   ########.fr       */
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

void	action(char *action)
{
	long	i;

	i = 0;
	while (action[i])
		write(1, &action[i], 1);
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