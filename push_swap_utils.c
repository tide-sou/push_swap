/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: matduart <matduart@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 18:45:30 by matduart          #+#    #+#             */
/*   Updated: 2026/12/02 15:12:29 by matduart         ###   ########.fr       */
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
