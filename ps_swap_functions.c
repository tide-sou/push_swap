/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ps_swap_functions.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: matduart <matduart@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 18:04:55 by matduart          #+#    #+#             */
/*   Updated: 2026/11/30 18:15:47 by matduart         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	swap(t_stack **stack)
{
	t_stack	*first;
	t_stack	*second;
	t_stack	*third;

	if (!*stack || !(*stack)->next)
		return ;
	first = *stack;
	second = (*stack)->next;
	first->prev = first->next;
	first->next = second->next;
	second->next = first;
	second->prev = NULL;
	*stack = second;
	if (second->next->next)
	{
		third = first->next;
		third->prev = first;
	}
}

char	*sa(t_stack **a)
{
	swap(a);
	return ("sa");
}

char	*sb(t_stack **b)
{
	swap(b);
	return ("sb");
}

char	*ss(t_stack **a, t_stack **b)
{
	swap(a);
	swap(b);
	return ("ss");
}
