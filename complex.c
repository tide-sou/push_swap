/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tide-sou <tide-sou@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 22:29:57 by tide-sou          #+#    #+#             */
/*   Updated: 2026/12/17 23:32:13 by tide-sou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

//radix lsd
#include "push_swap.h"

static int  get_max_bits(t_data *data)
{
    t_stack *stack;
    int     max;
    int     bits;

    max = 0;
    bits = 1;
    stack = data->a;
    while (stack)
    {
        if (stack->index > max)
            max = stack->index;
        stack = stack->next;
    }
    while ((max >> 1) > 0)
    {
        max >>= 1;
        bits++;
    }
    return (bits);
}
