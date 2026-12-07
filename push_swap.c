/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: matduart <matduart@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 18:35:08 by matduart          #+#    #+#             */
/*   Updated: 2026/12/07 17:41:50 by matduart         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

//main function

#include "push_swap.h"
#include <stdlib.h>

long	ft_atoi(char *arg)
{
	int		i;
	long	sign;
	long	n;

	i = 0;
	sign = 1;
	n = 0;
	if (arg[i++] == '-')
		sign = -1;
	while (arg[i] >= '0' && arg[i] <= '9')
	{
		n = (n * 10) + (long)(arg[i] - '0');
		i++;
	}
	return (n);
}
t_stack *new_node(long content)
{
	t_stack	*node;

	node = malloc(sizeof(t_stack));
	if (!node)
		return (NULL);
	node->content = content;
	node->next = NULL;
	node->prev = NULL;
	return (node);
}

void	add_to_back(t_stack **head, t_stack *new_node)
{
	t_stack *last;

	last = *head;
	while (last->next)
		last = last->next;
	last->next = new_node;
	new_node->prev = last;
}

t_stack *new_stack(char  **argv)
{
	int		i;
	t_stack	*first;

	i = 0;
	if (argv[i])
		first = new_node(ft_atoi(argv[i]));
	else
	 	return (NULL);
	while (argv[i])
	{
		add_to_back(&first, new_node(ft_atoi(argv[i])));
		i++;
	}
	return (first);
}

int	main(int argc, char **argv)
{
	t_stack	*head;

	head = new_stack(argv);
	
}
