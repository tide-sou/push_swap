/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ps_rotate_functions.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: matduart <matduart@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 16:56:35 by matduart          #+#    #+#             */
/*   Updated: 2026/11/28 17:50:00 by matduart         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	rotate(t_stack **stack)
{
	t_stack	*firstnode;
	t_stack	*lastnode;

	if (!*stack)
		return ;
	firstnode = *stack;
	lastnode = last_node(stack);
	if (firstnode == lastnode)
		return ;
	if (firstnode->next == lastnode)
	{
		swap(stack);
		return ; 
	}
	next_is_head(stack);
	lastnode->next = firstnode;
	firstnode->prev = lastnode;
	firstnode->next = NULL;
}

void	ra(t_stack **a)
{
	rotate(a);
}

void	rb(t_stack **b)
{
	rotate(b);
}