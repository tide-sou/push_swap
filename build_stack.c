/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   build_stack.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mateus <mateus@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 18:35:08 by matduart          #+#    #+#             */
/*   Updated: 2026/12/18 16:39:59 by mateus           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

//main function

#include "push_swap.h"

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
	while (arg[i] && arg[i] >= '0' && arg[i] <= '9')
	{
		n = (n * 10) + (long)(arg[i] - '0');
		i++;
	}
	return (n);
}

t_stack	*new_node(long content)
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
	t_stack	*last;

	last = *head;
	while (last->next)
		last = last->next;
	last->next = new_node;
	new_node->prev = last;
}

t_stack	*new_stack(char **argv)
{
	int		i;
	t_stack	*first;
	t_stack	*newnode;

	i = 0;
	if (argv[i])
		first = new_node(ft_atoi(argv[i]));
	else
		return (NULL);
	if (!first)
		return (NULL);
	while (argv[i])
	{
		if (test_dups(&first))
			return (NULL);
		newnode = new_node(ft_atoi(argv[i]));
		if (!newnode)
		{
			free_all(&first);
			return (NULL);
		}
		add_to_back(&first, newnode);
		i++;
	}
	return (first);
}

t_stack	*build_stack(char **argv)
{
	t_stack	*head;
	int		bench;
	int		flag;

	if (argv[1][0] == '-')
	{
		flag = check_flag(argv[1]);
		argv++;
	}
	if (flag == 1)
	{
		bench = flag;
		flag = check_flag(argv[1]);
		argv++;
	}
	if (flag == -1)
	{
		action("Error\n");
		exit(EXIT_FAILURE);
	}
	head = new_stack(argv);
	if (!head)
	{
		action("Error\n");
		exit(EXIT_FAILURE);
	}
}
