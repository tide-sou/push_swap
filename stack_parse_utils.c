/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_parse_utils.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mateus <mateus@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 17:00:00 by mateus            #+#    #+#             */
/*   Updated: 2026/12/18 17:00:00 by mateus           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

#include <limits.h>

static int	read_digits(const char *s, int *i, int sign, long *number)
{
	int		digit;
	long	limit;

	limit = -INT_MAX;
	if (sign < 0)
		limit = INT_MIN;
	*number = 0;
	while (s[*i] >= '0' && s[*i] <= '9')
	{
		digit = s[*i] - '0';
		if (*number < (limit + digit) / 10)
			return (-1);
		*number = *number * 10 - digit;
		(*i)++;
	}
	return (0);
}

int	ps_read_number(const char *s, int *i, long *value)
{
	int		sign;
	long	number;

	sign = 1;
	if (s[*i] == '-' || s[*i] == '+')
	{
		if (s[*i] == '-')
			sign = -1;
		(*i)++;
	}
	if (s[*i] < '0' || s[*i] > '9')
		return (-1);
	if (read_digits(s, i, sign, &number))
		return (-1);
	if (s[*i] && !(s[*i] == ' ' || (s[*i] >= '\t' && s[*i] <= '\r')))
		return (-1);
	*value = number;
	if (sign > 0)
		*value = -number;
	return (0);
}
