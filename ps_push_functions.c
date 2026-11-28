/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ps_push_functions.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: matduart <matduart@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 21:58:26 by matduart          #+#    #+#             */
/*   Updated: 2026/11/28 17:50:14 by matduart         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	push(t_stack **to_take, t_stack **to_push)
{
	t_stack	*take;
	t_stack	*top_push;

	if (!*to_take)
		return ;
	take = *to_take;
	if ((*to_take)->next)
		next_is_head(to_take);
	else
		*to_take = NULL;
	if (*to_push)
	{
		top_push = *to_push;
		take->next = top_push;
		top_push->prev = take;
	}
	else
		take->next = NULL;
	*to_push = take;
}

void	pa(t_stack **b, t_stack **a)
{
	push(b, a);
}

void	pb(t_stack **a, t_stack **b)
{
	push(a, b);
}
