/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: matduart <matduart@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 18:35:08 by matduart          #+#    #+#             */
/*   Updated: 2026/12/04 17:09:37 by matduart         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

//main function

#include "push_swap.h"

static int	invalid(char *arg)
{
	int	i;

	i = 0;
	while (arg[i])
	{
		
	}
}

static int	check_for_error(char **argv)
{
	int	i;

	i = 1;
	while (argv[i])
	{
		if (argv[i])
			
	}
	return (0);
}

static long ft_atoi(char *num)
{
	long	n;
	int		sign;
	int		i;

	i = 0;
	sign = 1;
	n = 0;
	if (num[i] == '-')
		sign = -1;
	while (num[i])
	{
		n = (n * 10) + (long)(num[i] - '0');
		i++;
	}
	return (n * sign);
}

static int	check_for_dups(t_stack **stack, long n)
{
	t_stack *node;

	node = *stack;
	while (node->next != NULL)
	{
		if (node->content == n)
			return (1);
		node = node->next;
	}
	return (0);
}

int	main(int argc, char **argv)
{
	int		i;
	t_stack *stack;
	long	number;

	if (check_for_error(argv))
		action("Error");
	i = 1;
	while (argv[i])
	{
		number = ft_atoi(argv[i]);
		if (!stack)
			add_node(number);
		if (!check_for_dups(&stack, argv[i][0]))
	}
}
