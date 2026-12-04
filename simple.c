/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mateus <mateus@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 15:10:16 by matduart          #+#    #+#             */
/*   Updated: 2026/12/04 15:17:22 by mateus           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void next_is_bigger(t_stack *node)
{
	if (node->next != NULL)
		return (0);
	if (node->content > node->next->content)
		return (1);
	return (0);
}

void	bubble(t_stack **a)
{
	while (compute_disorder(a) != 0)
	{
		if (!next_is_bigger(*a))
			action(sa(a));
		action(rra(a));		
	}
}
