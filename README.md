*This project has been created as part of the 42 curriculum by matduart, tide-sou.*

# push_swap

## Description

`push_swap` sorts a list of unique integers using two stacks (`a` and `b`) and
a fixed set of 11 operations (`sa sb ss pa pb ra rb rr rra rrb rrr`). The
program prints the list of operations, one per line, that leaves stack `a`
sorted in ascending order (smallest on top) and stack `b` empty. The goal is to
use as few operations as possible.

The binary embeds four strategies and picks one at runtime:

| Flag         | Strategy                              | Complexity (in push_swap operations) |
|--------------|---------------------------------------|--------------------------------------|
| `--simple`   | Selection sort (min extraction)       | O(n²)                                |
| `--medium`   | Bucket sort (≈ 0.4·√n buckets)        | O(n√n)                               |
| `--complex`  | LSD radix sort (binary, on ranks)     | O(n log n)                           |
| `--adaptive` | Chooses one of the above by disorder  | depends on the regime (default)      |

`--bench` can be combined with any of them. It prints metrics on **stderr**;
the operations are still printed on **stdout**, so the output can be piped
into the checker at the same time.

## Instructions

```sh
make            # builds ./push_swap
make clean      # removes object files
make fclean     # removes objects and the binary
make re         # fclean + all
```

```sh
./push_swap 2 1 3 6 5 8                    # adaptive (default)
./push_swap --simple 5 4 3 2 1             # force O(n²)
./push_swap --complex "4 67 3 87 23"       # arguments may also be quoted lists
ARG="4 67 3 87 23"; ./push_swap $ARG | ./checker_linux $ARG
shuf -i 0-9999 -n 500 > args.txt
./push_swap --bench $(cat args.txt) 2> bench.txt | ./checker_linux $(cat args.txt)
```

Rules:
- The optional flags must come **before** the numbers; at most one strategy flag and one `--bench`.
- No arguments: prints nothing.
- An already sorted stack: prints no operation.
- Invalid input (non-integer, outside the `int` range, duplicates, unknown `--flag`, empty argument, flags without numbers): prints `Error` on stderr and exits with status 1.

Example of the `--bench` output (stderr):

```
[bench] disorder: 40.00%
[bench] strategy: Adaptive / O(n√n)
[bench] total_ops: 14
[bench] sa: 0 sb: 0 ss: 0 pa: 5 pb: 5
[bench] ra: 0 rb: 3 rr: 0 rra: 0 rrb: 1 rrr: 0
```

## Disorder metric

`disorder = mistakes / total_pairs`, where a mistake is a pair `i < j` with
`a[i] > a[j]`. It is computed once, before any move. 0 means sorted, 1 means
reverse-sorted. A random permutation has a disorder close to 0.5.

## Algorithms

Complexities are counted in **push_swap operations** (not CPU time). The
medium and complex strategies work on the rank of each value (`index`,
0..n-1), which is computed once and costs no operation.

### Simple — selection sort by min extraction (O(n²))
While `a` is not sorted: find the smallest value of `a`, rotate `a` the
shortest way (`ra` or `rra`) until it is on top, and `pb` it. When `a` is
sorted, `pa` everything back. The extracted values reach `b` in increasing
order, so `b` has the largest of them on top: pushing them back one by one
puts the smallest on top of `a`, and everything left in `a` is larger than
everything in `b`.

Cost: at most n-1 extractions, each at most ⌊size/2⌋ rotations + 1 `pb`, plus
at most n-1 `pa`: ≤ n²/4 + 2n operations, so **O(n²)**. Space: O(1) besides
the stacks. The "is `a` sorted?" test only reads the nodes (no operation), so
a nearly sorted stack stops early.

### Medium — bucket sort (O(n√n))
Values are ranked, then split into k = max(1, ⌊⌊√n⌋·2/5⌋) buckets of
s = ⌈n/k⌉ = Θ(√n) consecutive ranks.

1. **Scatter.** For each bucket, in increasing order: `ra` until the top of
   `a` belongs to the bucket, `pb`; if the value is in the lower half of its
   bucket, also `rb` (it goes to the bottom of `b`; upper-half values stay on
   top). `a` is only ever rotated *forward*, so for one bucket the top
   of `a` goes around the stack at most once: ≤ n `ra` + s `pb` + s `rb`.
   Over k buckets: ≤ k(n + 2s) = **O(n√n)**.
2. **Pull back.** Seen as a circle, `b` is
   `U(k-1) … U(0) L(0) … L(k-1)` (U = upper halves, L = lower halves). Values
   are pulled back from the largest to the smallest, so the next value is
   always inside the current group or the adjacent one: at most s rotations of
   `b` (`rb` or `rrb`, shortest way) plus one `pa` per value:
   ≤ n(s + 1) = **O(n√n)**.

Total: **O(n√n)**. Space: O(1) besides the stacks (the rank is stored in each node).
TODO(authors): explain why k = 2·⌊√n⌋/5 was chosen (the bound above holds for any k = Θ(√n); the constant is a tuning choice).

### Complex — LSD radix sort (O(n log n))
Values are replaced by their rank, so they form a permutation of 0..n-1 and
need b = ⌊log₂(n-1)⌋ + 1 bits. For each bit, from the least to the most
significant: values whose bit is 0 go to `b` (`pb`), the others are rotated
(`ra`); then everything in `b` is pushed back (`pa`). One pass costs n
operations (`pb` or `ra`) plus one `pa` per `pb`, i.e. ≤ 2n, so the total is
≤ 2n·b = **O(n log n)**. Because the ranks are a permutation, the count does
not depend on the input order (1084 operations for 100 numbers, 6784 for 500).
Space: O(1) besides the stacks.

### Adaptive (default)
| Disorder       | Strategy | Complexity |
|----------------|----------|------------|
| < 0.2          | simple   | O(n²)      |
| 0.2 ≤ d < 0.5  | medium   | O(n√n)     |
| ≥ 0.5          | complex  | O(n log n) |

The thresholds are the regimes required by the subject. Why these methods:
- **< 0.2**: the selection sort stops as soon as `a` is sorted, so a stack that
  is almost sorted is finished after a few extractions; its worst case is still O(n²).
- **0.2 – 0.5**: the bucket sort has the best constant of the three on
  medium/random-looking input.
- **≥ 0.5**: radix sort has a cost that does not depend on the input, with a
  guaranteed O(n log n) bound.

Space of the adaptive mode: the disorder is computed with two loops and no
extra memory; the time/space of the chosen strategy applies.

## Performance

Random inputs, 50 runs each, every output verified with the provided checker:

| Strategy    | 100 numbers (avg / max) | 500 numbers (avg / max) |
|-------------|-------------------------|-------------------------|
| adaptive    | 846 / 1084              | 6193 / 6784             |
| `--medium`  | 636 / 682               | 5783 / 6047             |
| `--complex` | 1084 / 1084             | 6784 / 6784             |
| `--simple`  | 1456 / 1627             | 32044 / 33905           |

The default (adaptive) mode stays below the "good" limits (1500 / 8000). A
random permutation has a disorder around 0.5, so the adaptive mode uses the
medium strategy on about half of the random inputs and radix on the others.
Stacks of 2, 3 or 5 numbers are not special-cased (worst cases: 3, 10 and 25
operations).

## Tests

- Every permutation of 1 to 6 numbers and random inputs of 10 to 250 numbers, for
  all four strategies, checked with the provided checker and with a build using
  `-fsanitize=address,undefined` (no error, no leak).
- Error cases: non-integers, `int` overflow, duplicates, empty argument, flags
  after the numbers, repeated or unknown flags.

## Contributions

- **matduart**: stack operations (swap/push/rotate/reverse rotate), stack helpers, argument parsing and stack building, disorder computation, benchmark mode, first versions of the simple strategy.
- **tide-sou**: medium strategy and complex strategies (bucket sort, LSD radix sort and their helpers), tuning of the strategies, final integration of the adaptive mode.

## Resources

- Push_swap subject (42 curriculum).
- Wikipedia: Big O notation, Selection sort, Bucket sort, Radix sort.
- AI usage: Claude (Anthropic) was used after the first implementation was
  finished, to review the code, to test it (checker, sanitizers, exhaustive
  small inputs) and to draft this README.