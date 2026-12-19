/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mateus <mateus@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 16:05:56 by mateus            #+#    #+#             */
/*   Updated: 2026/12/18 17:49:06 by mateus           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	start_names(t_data *d)
{
	d->names[0] = "sa";
	d->names[1] = "sb";
	d->names[2] = "ss";
	d->names[3] = "pa";
	d->names[4] = "pb";
	d->names[5] = "ra";
	d->names[6] = "rb";
	d->names[7] = "rr";
	d->names[8] = "rra";
	d->names[9] = "rrb";
	d->names[10] = "rrr";
}

void	start_data(t_data *d)
{
	int	i;

	d->a = NULL;
	d->b = NULL;
	d->bench = 0;
	d->t_ops = 0;
	d->type = -1;
	d->used = ALG_ADAPTIVE;
	d->disorder = 0;
	i = 0;
	while (i < 11)
	{
		d->n_ops[i] = 0;
		i++;
	}
	start_names(d);
}

int	main(int argc, char **argv)
{
	t_data	data;

	if (argc < 2)
		return (0);
	start_data(&data);
	data.a = build_stack(argv + 1);
	if (!data.a)
	{
		write(2, "Error\n", 6);
		return (EXIT_FAILURE);
	}
	data.b = NULL;
	radix_sort(&data);
	free_all(&data.a);
	free_all(&data.b);
	return (0);
}
