/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   disorder_calculator.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: matduart <matduart@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 17:18:38 by matduart          #+#    #+#             */
/*   Updated: 2026/12/02 13:56:37 by matduart         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"



double	compute_disorder(t_stack **stack)
{
	double	mistakes;
	double	total_pairs;
	t_stack	*head;
	t_stack *next;

	head = *stack;
	if (head->next == NULL)
		return (1);
	mistakes = 0;
	total_pairs = 0;
	while (head->next != NULL)
	{
		next = head->next;
		while (next != NULL)
		{
			total_pairs += 1;
			if (head->content > next->content)
				mistakes += 1;
			next = next->next;
		}
		head = head->next;
	}
	return (mistakes / total_pairs);
}
