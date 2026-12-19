/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap_utils2.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tide-sou <tide-sou@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 16:53:43 by mateus            #+#    #+#             */
/*   Updated: 2026/12/18 03:00:15 by tide-sou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	free_all(t_stack **stack)
{
	t_stack	*next;
	t_stack	*node;

	if (!stack || !*stack)
		return ;
	node = *stack;
	while (node)
	{
		next = node->next;
		free(node);
		node = next;
	}
	*stack = NULL;
}

static int	flag_match(char *arg, char *flag)
{
	int	i;

	i = 0;
	while (arg[i] && flag[i] && arg[i] == flag[i])
		i++;
	return (!arg[i] && !flag[i]);
}

int	check_flag(char *arg)
{
	if (flag_match(arg, "--bench"))
		return (1);
	if (flag_match(arg, "--simple"))
		return (2);
	if (flag_match(arg, "--medium"))
		return (3);
	if (flag_match(arg, "--complex"))
		return (4);
	if (flag_match(arg, "--adaptive"))
		return (5);
	if (*arg == '-')
		arg++;
	if (!*arg)
		return (-1);
	while (*arg)
	{
		if (*arg < '0' || *arg > '9')
			return (-1);
		arg++;
	}
	return (0);
}

void	assign_index(t_stack *a)
{
	t_stack	*cur;
	t_stack	*other;
	int		rank;

	cur = a;
	while (cur)
	{
		rank = 0;
		other = a;
		while (other)
		{
			if (other->content < cur->content)
				rank++;
			other = other->next;
		}
		cur->index = rank;
		cur = cur->next;
	}
}
