/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: matduart <matduart@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 10:00:00 by matduart          #+#    #+#             */
/*   Updated: 2026/12/11 10:00:00 by matduart         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
 * MEDIUM STRATEGY - chunk sort - O(n * sqrt(n)) operations
 * ========================================================
 *
 * In one sentence: send the numbers to b one group ("chunk") at a time,
 * smallest group first, then bring them back to a biggest first.
 *
 * Everything works on the "index" of each node (its rank, 0 .. n - 1),
 * see assign_index in sort_utils.c.
 *
 * PHASE 1 - push_chunks (a -> b)
 *   - Indices are split in consecutive chunks of "chunk" values:
 *     [0 .. chunk - 1], [chunk .. 2 * chunk - 1], ...
 *   - We ra until the top of a belongs to the current chunk, then pb.
 *   - Inside each chunk, the LOWER half is sent to the bottom of b (rb)
 *     and the UPPER half stays on the top of b. With 3 chunks, b ends up
 *     like this (top to bottom):
 *
 *            top ->  [upper half of chunk 2]   <- biggest chunk
 *                    [upper half of chunk 1]
 *                    [upper half of chunk 0]
 *                    [lower half of chunk 0]
 *                    [lower half of chunk 1]
 *         bottom ->  [lower half of chunk 2]   <- biggest chunk
 *
 *     Think of b as a circle: the bottom touches the top (that is what
 *     rb / rrb do). Every chunk is ONE continuous piece of that circle,
 *     and the biggest chunk left always sits across the top/bottom seam.
 *
 * PHASE 2 - push back (b -> a), in medium_sort
 *   - The biggest number still in b is always index stack_size(b) - 1.
 *   - Rotate b the cheaper way (rb or rrb) until it is on top, then pa.
 *   - a is filled from the biggest down to the smallest, so a is sorted.
 *
 * COMPLEXITY (we count printed operations; n = size, c = chunk size)
 *   Phase 1: one full turn of a (at most n ra) meets every member of the
 *            current chunk, and there are about n / c chunks:
 *            at most n * (n / c) ra, plus n pb, plus at most n rb.
 *   Phase 2: the biggest number of b is inside the chunk on the seam, and
 *            that chunk has at most c numbers, so reaching it takes at most
 *            c rotations, plus 1 pa: at most n * (c + 1).
 *   With c = 2.5 * sqrt(n):
 *            n * n / (2.5 * sqrt(n)) + n * 2.5 * sqrt(n) + 3n
 *            = O(n * sqrt(n))
 *   Extra memory: O(1) (a few ints, the nodes already exist).
 *
 * MEASURED on random inputs: about 610 ops for 100 numbers and about
 * 5550 ops for 500 numbers.
 */

/*
 * get_chunk_size
 * --------------
 * How many indices go in one chunk: 2.5 * sqrt(size), rounded down.
 *
 * - "root" grows while (root + 1) * (root + 1) still fits in size, so at
 *   the end root = sqrt(size) rounded down. We do it by hand because
 *   sqrt() from <math.h> is not in the allowed functions.
 * - root * 5 / 2 is root * 2.5 using only integers.
 *     100 numbers -> root 10 -> chunk 25 -> 4 chunks
 *     500 numbers -> root 22 -> chunk 55 -> 10 chunks (the last one small)
 * - Why 2.5? Small chunks make phase 1 expensive (more full turns of a).
 *   Big chunks make phase 2 expensive (the max can be further away).
 *   We tried 1, 1.5, 2, 2.5, 3, 3.5 and 4: 2.5 gave the fewest operations
 *   for both 100 and 500 numbers. Any constant keeps O(n * sqrt(n)).
 */
static int	get_chunk_size(int size)
{
	int	root;

	root = 1;
	while ((root + 1) * (root + 1) <= size)
		root++;
	return (root * 5 / 2);
}

/*
 * rotate_lower_half
 * -----------------
 * Called right after a pb, ONLY when the number we just pushed is in the
 * lower half of its chunk. Its job: send that number to the bottom of b.
 *
 * - Normal case: rb (the top of b goes to the bottom).
 * - Free bonus: if the new top of a does NOT belong to the chunks we may
 *   push now (index >= limit), the very next move would be an ra anyway.
 *   rr does ra and rb together in ONE printed line: one operation saved.
 * - If b has a single node, rb would change nothing, so we skip it
 *   (that is the "(*b)->next" test) instead of printing a useless line.
 *   rr stays fine in that case: it is simply the ra we needed.
 */
static void	rotate_lower_half(t_stack **a, t_stack **b, int limit)
{
	if (*a && (*a)->index >= limit)
		action(rr(a, b));
	else if ((*b)->next)
		action(rb(b));
}

/*
 * push_chunks  (PHASE 1: a -> b)
 * -----------
 * Variables:
 * - chunk:  how many indices per chunk (from get_chunk_size).
 * - limit:  every index < limit may be pushed now. It starts at chunk,
 *           so the first chunk is 0 .. chunk - 1.
 * - pushed: how many numbers we already sent to b.
 *
 * Loop until a is empty:
 * - Top of a has index < limit: it is in the current chunk -> pb.
 *     - pushed == limit means every index below limit is now in b (only
 *       those are ever pushed, and there are exactly "limit" of them).
 *       The chunk is done: open the next one with limit += chunk.
 *     - index % chunk is the place of the number INSIDE its own chunk
 *       (0 .. chunk - 1). Below chunk / 2 means lower half: send it to
 *       the bottom of b with rotate_lower_half.
 * - Otherwise it belongs to a later chunk: ra to look at the next number.
 *
 * Why the two halves? Phase 2 always hunts for the biggest number. With
 * the upper half on top and the lower half at the bottom, the chunk we
 * are emptying is always around the top/bottom seam of b, so its biggest
 * number is close to the top OR close to the bottom: few rb / rrb.
 *
 * The last chunk can be smaller (500 = 9 * 55 + 5). Then pushed never
 * reaches limit, but a becomes empty and the loop stops anyway.
 */
static void	push_chunks(t_stack **a, t_stack **b, int chunk)
{
	int	pushed;
	int	limit;

	pushed = 0;
	limit = chunk;
	while (*a)
	{
		if ((*a)->index < limit)
		{
			action(pb(a, b));
			pushed++;
			if (pushed == limit)
				limit += chunk;
			if ((*b)->index % chunk < chunk / 2)
				rotate_lower_half(a, b, limit);
		}
		else
			action(ra(a));
	}
}

/*
 * bring_to_top_b
 * --------------
 * Rotates b until the node at position "pos" (0 = top) is on top, using
 * the cheaper direction.
 *
 * - pos <= size / 2: the node is in the upper half of b. Each rb lifts
 *   every node by one place, so pos rb bring it to the top.
 *   "while (pos-- > 0)" runs exactly pos times.
 * - Otherwise it is closer to the bottom. Each rrb takes the bottom node
 *   to the top, and we need (size - pos) of them.
 *   "while (pos++ < size)" runs exactly size - pos times.
 */
static void	bring_to_top_b(t_stack **b, int pos)
{
	int	size;

	size = stack_size(*b);
	if (pos <= size / 2)
	{
		while (pos-- > 0)
			action(rb(b));
	}
	else
	{
		while (pos++ < size)
			action(rrb(b));
	}
}

/*
 * medium_sort  (entry point of the medium strategy)
 * -----------
 * 1. a empty or already sorted: print nothing and leave.
 * 2. assign_index: turn the values into ranks 0 .. n - 1.
 * 3. PHASE 1: push_chunks sends everything to b, chunk by chunk.
 * 4. PHASE 2: while b is not empty:
 *    - max = stack_size(b) - 1. Why? a is filled from the biggest number
 *      downwards, so b always holds exactly the indices
 *      0 .. stack_size(b) - 1, and the biggest of those is size - 1.
 *    - Find where max is, bring it to the top of b, pa.
 *    Every pa puts a number on top of numbers that are all bigger than
 *    it, so a stays sorted the whole time.
 */
void	medium_sort(t_stack **a, t_stack **b)
{
	int	max;

	if (!*a || is_sorted(*a))
		return ;
	assign_index(*a);
	push_chunks(a, b, get_chunk_size(stack_size(*a)));
	while (*b)
	{
		max = stack_size(*b) - 1;
		bring_to_top_b(b, position_of_index(*b, max));
		action(pa(b, a));
	}
}
