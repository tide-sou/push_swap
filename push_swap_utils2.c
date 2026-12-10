/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap_utils2.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mateus <mateus@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 16:53:43 by mateus            #+#    #+#             */
/*   Updated: 2026/12/10 22:20:35 by mateus           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	free_all(t_stack **stack)
{
	t_stack *next;
	t_stack *node;

	node = *stack;
	if (!node->next)
	{
		free(node);
		return ;
	}
	while (node)
	{
		next = node->next;
		free(node);
		node = next;
	}
}

int	check_flag(char *arg)
{
	char	*flags[] = {"", "--bench", "--simple", "--medium", "--complex", "--adaptive"};
	int		i;

	i = 0;
	while (flags[i])
	{
		if (flags[i] == arg)
			return (i);
	}
	if (*arg == '-')
		arg++;
	while (arg)
	{
		if (!(*arg < '9' && *arg > '0'))
			return (-1);
		arg++;
	}
	return (0);
}
