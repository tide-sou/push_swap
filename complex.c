/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: matduart <matduart@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 10:00:00 by matduart          #+#    #+#             */
/*   Updated: 2026/12/11 10:00:00 by matduart         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
 * COMPLEX STRATEGY - LSD binary radix sort - O(n log n) operations
 * ================================================================
 *
 * Idea: write every index (0 .. n - 1) in binary and sort by ONE bit at a
 * time, starting with the Least Significant Digit (bit 0, the rightmost).
 *
 * One pass on bit k:
 *   - Look at each number of a exactly once (n times):
 *       bit k is 0 -> pb   (park it in b)
 *       bit k is 1 -> ra   (keep it in a, look at the next one)
 *   - Then pa everything back.
 *   - Result: every number with a 0 on bit k is now above every number
 *     with a 1 on bit k, and inside each group the old order is kept.
 *
 * Example, indices 2 1 3 0 (top first), 2 bits:
 *   binary            10  01  11  00
 *   bit 0: 2 and 0 have a 0 -> pb ; 1 and 3 have a 1 -> ra
 *          after pa pa:          a = 2 0 1 3
 *   bit 1: 0 and 1 have a 0 -> pb ; 2 and 3 have a 1 -> ra
 *          after pa pa:          a = 0 1 2 3   sorted!
 *
 * Why does it work? Each pass is STABLE: numbers with the same bit keep
 * the order the previous passes gave them.
 *   - The 0s go to b in order (b reverses them), then pa reverses them
 *     again: original order.
 *   - Each 1 gets exactly one ra, so the 1s keep their order too.
 * So after the pass on bit k, a is sorted by its last k + 1 bits. After
 * the pass on the highest bit, a is sorted by all its bits: sorted.
 *
 * COMPLEXITY (we count printed operations)
 *   bits = number of bits of n - 1, about log2(n)   (100 -> 7, 500 -> 9)
 *   each pass: exactly n (pb or ra) + at most n pa  =  at most 2n
 *   total: at most 2 * n * log2(n)  =  O(n log n)
 *   Extra memory: O(1).
 *
 * MEASURED: 1084 ops for 100 numbers and 6784 for 500 numbers. Radix does
 * not care how mixed the input is: the number of pb only depends on how
 * many indices have a 0 on each bit, so it is the same for every input
 * of that size (unless a gets sorted early, see complex_sort).
 */

/*
 * count_bits
 * ----------
 * How many bits do we need to write "max" in binary?
 * - We shift max to the right (max >> bits) until nothing is left.
 *     max = 99   (1100011)    -> 7 bits
 *     max = 499  (111110011)  -> 9 bits
 * - We call it with max = n - 1, the biggest index. A pass on a higher bit
 *   would be useless: every index has a 0 there, so it would only print
 *   n pb and n pa and change nothing.
 */
static int	count_bits(int max)
{
	int	bits;

	bits = 0;
	while ((max >> bits) != 0)
		bits++;
	return (bits);
}

/*
 * radix_pass
 * ----------
 * One pass of the radix sort on bit number "bit".
 *
 * - (*a)->index >> bit slides the bit we want to the rightmost place, and
 *   & 1 keeps only that bit, so the result is 0 or 1.
 *     index 6 = 110, bit 1:   110 >> 1 = 11,   11 & 1 = 1
 * - The loop runs exactly "size" times (i counts them): every number of a
 *   is looked at once, no more. "while (*a)" would NOT work: the numbers
 *   with a 1 stay in a, so a never becomes empty and we would loop forever.
 * - At the end b holds the 0s: pa them all back on top of the 1s.
 */
static void	radix_pass(t_stack **a, t_stack **b, int bit, int size)
{
	int	i;

	i = 0;
	while (i < size)
	{
		if ((((*a)->index >> bit) & 1) == 0)
			action(pb(a, b));
		else
			action(ra(a));
		i++;
	}
	while (*b)
		action(pa(b, a));
}

/*
 * complex_sort  (entry point of the complex strategy)
 * ------------
 * 1. a empty or already sorted: print nothing and leave.
 * 2. assign_index: values -> ranks 0 .. n - 1 (never negative, no gaps).
 * 3. bits = how many passes we need (number of bits of the biggest index).
 * 4. One radix_pass per bit, from bit 0 upwards.
 *    Small bonus: we stop early if a is already sorted. Checking costs
 *    no operation (is_sorted only reads the stack), and every pass we
 *    skip saves between n and 2n operations.
 */
void	complex_sort(t_stack **a, t_stack **b)
{
	int	size;
	int	bits;
	int	bit;

	if (!*a || is_sorted(*a))
		return ;
	assign_index(*a);
	size = stack_size(*a);
	bits = count_bits(size - 1);
	bit = 0;
	while (bit < bits && !is_sorted(*a))
	{
		radix_pass(a, b, bit, size);
		bit++;
	}
}
