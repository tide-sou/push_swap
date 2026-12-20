/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mateus <mateus@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 17:53:29 by mateus            #+#    #+#             */
/*   Updated: 2026/12/20 14:58:06 by mateus           ###   ########.fr       */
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

static const char	*algorithm_name(int algorithm)
{
	if (algorithm == ALGORITHM_SIMPLE)
		return ("simple");
	if (algorithm == ALGORITHM_MEDIUM)
		return ("medium");
	if (algorithm == ALGORITHM_COMPLEX)
		return ("complex");
	if (algorithm == ALGORITHM_ADAPTIVE)
		return ("adaptive");
	return ("unknown");
}

void	show_bench(t_data *data)
{
	int	i;

	write_text("/////////////[BENCH]/////////////\n\n");
	write_text("[bench] disorder: ");
	write_disorder(data->disorder);
	write_text("\n[bench] algorithm: ");
	write_text(algorithm_name(data->algorithm));
	write_text("\n[bench] total_ops: ");
	write_number(data->t_ops);
	write_text("\n");
	i = 0;
	while (i < 11)
	{
		write_text("[bench] ");
		write_text(data->names[i]);
		write_text(": ");
		write_number(data->n_ops[i]);
		write_text("\n");
		i++;
	}
}
