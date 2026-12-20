/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mateus <mateus@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 16:05:56 by mateus            #+#    #+#             */
/*   Updated: 2026/12/20 15:05:25 by mateus           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <stdlib.h>

static int	set_flag(t_data *data, int flag, int *algorithm_set)
{
	if (flag == FLAG_BENCH)
	{
		if (data->bench)
			return (-1);
		data->bench = 1;
		return (0);
	}
	if (*algorithm_set)
		return (-1);
	if (flag == FLAG_SIMPLE)
		data->algorithm = ALGORITHM_SIMPLE;
	else if (flag == FLAG_MEDIUM)
		data->algorithm = ALGORITHM_MEDIUM;
	else if (flag == FLAG_COMPLEX)
		data->algorithm = ALGORITHM_COMPLEX;
	else if (flag == FLAG_ADAPTIVE)
		data->algorithm = ALGORITHM_ADAPTIVE;
	*algorithm_set = 1;
	return (0);
}

static int	parse_flags(int argc, char **argv, t_data *data)
{
	int	i;
	int	flag;
	int	algorithm_set;

	i = 1;
	algorithm_set = 0;
	while (i < argc)
	{
		flag = check_flag(argv[i]);
		if (flag == FLAG_NOT_FOUND)
			break ;
		if (flag == FLAG_INVALID || set_flag(data, flag, &algorithm_set))
			return (-1);
		i++;
	}
	return (i);
}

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
	d->algorithm = ALGORITHM_ADAPTIVE;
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
	int		first_arg;
	int		built;

	if (argc < 2)
		return (0);
	start_data(&data);
	first_arg = parse_flags(argc, argv, &data);
	if (first_arg < 0 || first_arg == argc)
	{
		write(2, "Error\n", 6);
		return (EXIT_FAILURE);
	}
	built = build_stack(argv + first_arg, &data);
	if (!data.a || built == EXIT_FAILURE)
	{
		write(2, "Error\n", 6);
		return (EXIT_FAILURE);
	}
	data.disorder = compute_disorder(&data.a);
	run_sort(&data);
	free_all(&data);
	return (EXIT_SUCCESS);
}
