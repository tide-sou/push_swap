/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mateus <mateus@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 17:53:29 by mateus            #+#    #+#             */
/*   Updated: 2026/12/20 16:12:33 by mateus           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	write_text(const char *text)
{
	int	length;

	length = 0;
	while (text[length])
		length++;
	write(2, text, length);
}

static void	write_number(unsigned int number)
{
	char	digits[10];
	int		length;

	length = 0;
	if (number == 0)
		digits[length++] = '0';
	while (number > 0)
	{
		digits[length++] = '0' + number % 10;
		number /= 10;
	}
	while (length > 0)
	{
		length--;
		write(2, &digits[length], 1);
	}
}

static void	write_disorder(double disorder)
{
	unsigned int	value;

	value = (unsigned int)(disorder * 10000 + 0.5);
	write_number(value / 100);
	write_text(".");
	if (value % 100 < 10)
		write_text("0");
	write_number(value % 100);
	write_text("%");
}

static void	write_algorithm(t_data *data)
{
	int	kind;

	kind = data->algorithm;
	if (kind == ALGORITHM_ADAPTIVE)
	{
		write_text("Adaptive / ");
		kind = ALGORITHM_COMPLEX;
		if (data->disorder < 0.5)
			kind = ALGORITHM_MEDIUM;
		if (data->disorder < 0.2)
			kind = ALGORITHM_SIMPLE;
	}
	else if (kind == ALGORITHM_SIMPLE)
		write_text("Simple / ");
	else if (kind == ALGORITHM_MEDIUM)
		write_text("Medium / ");
	else
		write_text("Complex / ");
	if (kind == ALGORITHM_SIMPLE)
		write_text("O(n²)");
	else if (kind == ALGORITHM_MEDIUM)
		write_text("O(n√n)");
	else
		write_text("O(n log n)");
}

void	show_bench(t_data *data)
{
	int	i;

	write_text("[bench] disorder: ");
	write_disorder(data->disorder);
	write_text("\n[bench] strategy: ");
	write_algorithm(data);
	write_text("\n[bench] total_ops: ");
	write_number(data->t_ops);
	write_text("\n");
	i = 0;
	while (i < 11)
	{
		if (i == 0 || i == 5)
			write_text("[bench] ");
		write_text(data->names[i]);
		write_text(": ");
		write_number(data->n_ops[i]);
		if (i == 4 || i == 10)
			write_text("\n");
		else
			write_text(" ");
		i++;
	}
}
