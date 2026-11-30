/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ps_rrotate_functions.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: matduart <matduart@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 16:57:08 by matduart          #+#    #+#             */
/*   Updated: 2026/11/30 18:15:07 by matduart         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	rrotate(t_stack **stack)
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
	prevnext_is_null(lastnode);
	lastnode->next = firstnode;
	firstnode->prev = lastnode;
	lastnode->prev = NULL;
	*stack = lastnode;
}

char	*rra(t_stack **a)
{
	rrotate(a);
	return ("rra");
}

char	*rrb(t_stack **b)
{
	rrotate(b);
	return ("rrb");
}

char	*rrr(t_stack **a, t_stack **b)
{
	rrotate(a);
	rrotate(b);
	return ("rrr");
}