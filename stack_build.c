/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_build.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mateus <mateus@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 23:20:00 by mateus            #+#    #+#             */
/*   Updated: 2026/12/12 23:45:00 by mateus           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	is_space(char c)
{
	return (c == ' ' || (c >= '\t' && c <= '\r'));
}

static t_stack	*new_node(long content)
{
	t_stack	*node;

	node = malloc(sizeof(t_stack));
	if (!node)
		return (NULL);
	node->content = content;
	node->index = 0;
	node->next = NULL;
	node->prev = NULL;
	return (node);
}

static int	append(t_stack **head, t_stack **last, long value)
{
	t_stack	*node;

	node = *head;
	while (node)
	{
		if (node->content == value)
			return (1);
		node = node->next;
	}
	node = new_node(value);
	if (!node)
		return (-1);
	if (!*head)
		*head = node;
	else
	{
		(*last)->next = node;
		node->prev = *last;
	}
	*last = node;
	return (0);
}

static int	parse_string(const char *s, t_stack **head, t_stack **last)
{
	int		i;
	int		parsed;
	long	value;

	i = 0;
	parsed = 0;
	while (s[i])
	{
		while (is_space(s[i]))
			i++;
		if (!s[i])
			break ;
		if (ps_read_number(s, &i, &value) || append(head, last, value))
			return (-1);
		parsed = 1;
	}
	return (parsed);
}

t_stack	*build_stack(char **argv)
{
	t_stack	*head;
	t_stack	*last;
	int		i;

	head = NULL;
	last = NULL;
	i = 0;
	while (argv[i])
	{
		if (parse_string(argv[i], &head, &last) <= 0)
		{
			free_all(&head);
			return (NULL);
		}
		i++;
	}
	return (head);
}
