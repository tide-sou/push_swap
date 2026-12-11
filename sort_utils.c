/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: matduart <matduart@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 10:00:00 by matduart          #+#    #+#             */
/*   Updated: 2026/12/11 10:00:00 by matduart         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
 * sort_utils.c
 * ============
 * Small helpers shared by the medium and the complex strategies.
 *
 * None of these functions print anything: they only READ the stacks.
 * That matters because the subject only counts printed operations
 * (sa, pb, ra...). Looking at a stack in C is free in that model.
 */

/*
 * stack_size
 * ----------
 * Counts how many nodes a stack has.
 *
 * - We receive the top node (t_stack *), not t_stack **, because we only
 *   read the stack: we never change which node is the top.
 * - "stack" is a local copy of the pointer, so "stack = stack->next" moves
 *   our copy down the list without touching the real stack.
 * - Each turn of the loop counts one node, until we fall off the end (NULL).
 */
int	stack_size(t_stack *stack)
{
	int	size;

	size = 0;
	while (stack)
	{
		size++;
		stack = stack->next;
	}
	return (size);
}

/*
 * is_sorted
 * ---------
 * Returns 1 if the stack is in ascending order from top to bottom, else 0.
 *
 * - Every node is compared with the node right below it.
 * - A bigger number above a smaller one means "not sorted": return 0.
 * - An empty stack, or a stack with one node, counts as sorted: the loop
 *   never runs and we return 1.
 *
 * Why we need it: if a is already sorted, push_swap must print NOTHING.
 * Both strategies call this first and leave immediately if it returns 1.
 */
int	is_sorted(t_stack *stack)
{
	while (stack && stack->next)
	{
		if (stack->content > stack->next->content)
			return (0);
		stack = stack->next;
	}
	return (1);
}

/*
 * position_of_index
 * -----------------
 * Returns how far from the top the node with a given index is:
 * 0 = it is the top node, 1 = second node, and so on.
 *
 * - We walk down the stack and count the steps until we meet the node
 *   whose index is the one we are looking for.
 * - The medium strategy uses it to know how many rb (or rrb) it needs to
 *   bring the biggest number of b to the top.
 */
int	position_of_index(t_stack *stack, int index)
{
	int	pos;

	pos = 0;
	while (stack && stack->index != index)
	{
		pos++;
		stack = stack->next;
	}
	return (pos);
}

/*
 * assign_index  (also called "normalization" or "ranking")
 * ------------
 * Gives every node its rank: the position it will have once a is sorted.
 * The smallest number gets index 0, the next one 1, ..., the biggest n - 1.
 *
 *      content:   42   -7   1000   3
 *      index:      2    0      3   1
 *
 * How: the index of a node is "how many numbers of the stack are smaller
 * than me". For each node (outer loop) we walk the whole stack again
 * (inner loop) and add 1 every time we meet a smaller number.
 * There are no duplicates (the parser refuses them), so every node gets a
 * different index.
 *
 * Why both strategies need it:
 * - Real values can be anything: negative, huge, with big gaps between
 *   them. Indices are always exactly 0, 1, 2, ..., n - 1.
 * - Medium: a chunk is "the 25 smallest", "the next 25"... That is just a
 *   range of indices, whatever the real values look like.
 * - Complex: radix reads the bits of each number. Negative numbers have
 *   weird bit patterns (two's complement); indices are never negative and
 *   only need as many bits as n - 1.
 * - Ranking never changes which number is bigger than which, so sorting
 *   the indices prints exactly the same operations as sorting the values.
 *
 * Cost: O(n^2) comparisons in C, but 0 Push_swap operations.
 * Memory: no malloc, the rank is stored in the node ("index" field).
 */
void	assign_index(t_stack *stack)
{
	t_stack	*node;
	t_stack	*other;

	node = stack;
	while (node)
	{
		node->index = 0;
		other = stack;
		while (other)
		{
			if (other->content < node->content)
				node->index++;
			other = other->next;
		}
		node = node->next;
	}
}
