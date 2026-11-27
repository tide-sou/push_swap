/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ps_push_functions.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: matduart <matduart@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 21:58:26 by matduart          #+#    #+#             */
/*   Updated: 2026/11/27 22:11:15 by matduart         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	push(t_stack **to_take, t_stack **to_push)
{
	t_stack *take;
	t_stack *take_next;
	t_stack *top_push;

	take = *to_take;
	take_next = (*to_take)->next;
	top_push = *to_push;
	take->next = top_push;
	top_push->prev = take;
}

void	pa(t_stack **b, t_stack **a)
{
	push(b, a);
}

void	pb(t_stack **a, t_stack **b)
{
	push(a, b);
}