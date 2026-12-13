*This project has been created as part of the 42 curriculum by mabuhila, rabushai*

# push_swap

## Description

**push_swap** is a sorting project in C. A stack **a** receives a list of unique integers and a stack **b** starts empty. Using only eleven instructions (`sa`, `sb`, `ss`, `pa`, `pb`, `ra`, `rb`, `rr`, `rra`, `rrb`, `rrr`), the program prints, on the standard output, a list of instructions that leaves stack **a** sorted in ascending order (smallest number on top) and stack **b** empty. The goal is to print as few instructions as possible.

The point of this version of the project is **algorithmic complexity**: the binary embeds four strategies and can pick one at runtime.

| Strategy | Flag | Complexity (in Push_swap operations) | Technique |
| :--- | :--- | :--- | :--- |
| Simple | `--simple` | O(n²) | Min-extraction (selection sort) |
| Medium | `--medium` | O(n√n) | Sliding-window chunk partitioning |
| Complex | `--complex` | O(n log n) | Recursive median-pivot quicksort on two stacks |
| Adaptive | `--adaptive` (default) | depends on the disorder | Measures the disorder of the input, then runs one of the three above |

Other features:

* **Disorder metric**: the fraction of out-of-order pairs of the input (0 = sorted, 1 = fully reversed), computed before any move.
* **Benchmark mode** (`--bench`): prints the disorder, the strategy used with its complexity class, the total number of operations and the count of each operation type, on `stderr`, so the operations on `stdout` can still be piped to a checker.
* **Strict error handling**: non-integers, values outside the `int` range, duplicates and bad flags print `Error` on `stderr`. All allocated memory is freed on every path.

---

## Instructions

### Requirements

A C compiler (`cc`) and `make`. The code follows the 42 Norm and is compiled with `-Wall -Wextra -Werror`. `ft_printf/` (with its embedded `libft/`) is built automatically by the main `Makefile`.

### Compilation

```bash
make          # builds ./push_swap (does not relink if nothing changed)
make clean    # removes object files
make fclean   # removes object files and the push_swap binary
make re       # fclean + all
```

### Usage

```
./push_swap [--simple | --medium | --complex | --adaptive] [--bench] <integers...>
```

* The numbers can be separate arguments or one quoted, space-separated string (or a mix).
* The first number is the top of stack a.
* Flags must come **before** the numbers. At most one strategy flag and one `--bench` are accepted, in any order. Without a strategy flag, `--adaptive` is used.
* With no numbers, or with an already sorted list, nothing is printed.

```bash
$ ./push_swap 3 2 1
sa
rra
$ ./push_swap "7 2 5 1 6 3 4" | wc -l       # count the operations
$ ./push_swap --simple 5 4 3 2 1             # force the O(n²) strategy
$ ./push_swap --complex 4 67 3 87 23 | ./checker_linux 4 67 3 87 23
OK
```

### Benchmark mode

`--bench` writes to `stderr` only, so the operations stay on `stdout`:

```bash
$ ./push_swap --bench --simple 5 4 3 2 1 2>&1 >/dev/null
[bench] disorder:  100.00%
[bench] strategy:  Simple / O(n^2)
[bench] total_ops:  14
[bench] sa:  0  sb:  0  ss:  0  pa:  5  pb:  5
[bench] ra:  1  rb:  0  rr:  0  rra:  3  rrb:  0  rrr:  0
```

Check the result and keep the report in a file at the same time:

```bash
ARG=$(shuf -i 1-5000 -n 500 | tr '\n' ' ')
./push_swap --bench $ARG 2> bench.txt | ./checker_linux $ARG
cat bench.txt
```

### Errors

The program prints `Error` followed by a newline on `stderr` (exit status 1) when:

* an argument is not an integer (letters, a lone `+`/`-`, decimals, `2x`, an empty or blank argument);
* a value is outside `[-2147483648, 2147483647]` (including very long numbers that would overflow a `long`);
* a value appears twice (`1` and `+1`, or `0` and `-0`, count as duplicates);
* a flag is repeated, two strategy flags are given, an unknown `--flag` is used, or a flag is placed after the numbers.

```bash
$ ./push_swap --adaptive 0 one 2 3
Error
$ ./push_swap --simple 3 2 3
Error
```

---

## Algorithms and technical justification

All complexities are expressed as the **number of Push_swap operations printed**, as required by the subject, not as the running time of an array-based algorithm. Stacks are singly linked lists (`libft` `t_list`) whose `content` field stores the integer directly, so no extra allocation is made per value. Each of the eleven instructions is one function that applies the move, writes its name on `stdout` and increments its counter (used by `--bench`).

### 1. Disorder metric (`disorder.c`)

Before any move, `compute_disorder` counts every pair `(i < j)` of stack a and divides the number of inverted pairs (`a[i] > a[j]`) by the total number of pairs, n(n-1)/2. The result is 0 for a sorted stack, 1 for a reversed one, and about 0.5 for a random permutation. It costs O(n²) comparisons and O(1) memory. These are CPU comparisons, not Push_swap operations.

### 2. Simple: min-extraction, O(n²) (`sort_simple.c`)

* **Mechanism:** repeat n times: find the smallest value left in a, bring it to the top by the shortest path (`ra` if it is in the first half, `rra` otherwise), and push it to b (`pb`). When a is empty, push everything back (`pa`). Because the minimums were pushed in ascending order, b's top is the largest value, so a ends up ascending.
* **Why this one:** it needs no preprocessing and O(1) extra memory. Its cost is the distance of each minimum from the top, which is small when the input is nearly sorted.
* **Bound:** step k (k elements left) needs at most ⌊k/2⌋ rotations plus one `pb`, and there are n final `pa`. Total ≤ n(n+1)/4 + 2n ≈ n²/4 + 2n = **O(n²)**. Extra space: **O(1)**.

### 3. Medium: sliding-window chunks, O(n√n) (`sort_medium.c`, `medium_utils.c`)

* **Mechanism:** values are first replaced by their rank in [0, n-1] (`medium_normalize`). With `chunk = ⌈√n⌉` and `pushed` = number of elements already sent to b, the top of a is handled as follows:
  * rank ≤ `pushed`: `pb` then `rb` (it goes to the bottom of b);
  * `pushed` < rank ≤ `pushed + chunk`: `pb` (it stays on top of b);
  * otherwise: `ra` (skip it for now).

  When a is empty, b is an "hourglass": small values at the bottom, the window values near the top. Then, repeatedly, the largest value of b is brought to the top by the shortest rotation (`rb` or `rrb`) and pushed back with `pa`, so a is built in descending order from the top and ends ascending.
* **Why this one:** the window keeps every element that must be moved close to the end of the stack it lives on, which cuts the rotation distance from O(n) to about O(√n) per element.
* **Bound (push phase, worst case):** every element that was pushed had rank ≤ `pushed` + `chunk`, so at any moment at least `chunk + 1` acceptable elements remain in a. A full pass over a therefore pushes at least `chunk + 1` elements (acceptable elements stay acceptable as `pushed` only grows). So there are at most n/(chunk+1) < √n passes, each costing at most n `ra`: at most n√n `ra` in total, plus at most n `pb`, n `rb`.
* **Extraction phase (argument and measurements):** the elements put on top of b come in push order with ranks in (t, t+chunk] for a strictly increasing t, so the largest of them is always within `chunk + 1` positions of the top. The elements sent to the bottom have a rank not greater than the number of elements pushed at that moment. We did not prove a tight worst-case bound for how the two groups interleave, so we measured it: on random, reversed, organ-pipe, rotated and interleaved inputs of 100, 500 and 1000 numbers, the longest run of `rb`/`rrb` before a `pa` never exceeded 0.7·√n. Extraction therefore costs O(√n) per element in practice.
* **Total: O(n√n)** operations (the push phase is a worst-case bound; the extraction phase rests on the argument and measurements above). Extra space: **O(n)** for a temporary rank array during normalization (freed before sorting).

### 4. Complex: recursive median-pivot quicksort, O(n log n) (`sort_complex.c`, `complex_utils.c`)

* **Mechanism:** values are replaced by their rank in [0, n-1] (`complex_normalize`). `qsort_a(len, min_rank)` sorts a segment of `len` elements at the top of a whose ranks are exactly `min_rank … min_rank+len-1`:
  * it returns at once if the segment is already sorted; segments of 2 or 3 elements are solved directly (`sa`, or a fixed sequence);
  * otherwise the pivot is `min_rank + len/2`. The `len` elements are scanned: rank < pivot → `pb`, otherwise `ra`. The rotated elements are then restored with `rra`;
  * the upper half left in a is sorted with `qsort_a`, then the lower half now in b with `qsort_b`.

  `qsort_b` is the mirror image: rank ≥ pivot → `pa`, otherwise `rb`, restore with `rrb`; the pushed upper half goes to `qsort_a`, the rest to `qsort_b`. Segments of 1 or 2 elements in b are finished with `pa` (and `sb` if needed). Finally the lower halves come back on top of the upper halves, so a is ascending.
* **Why this one:** ranks form a permutation of [0, n-1], so the pivot is the **exact median** of every segment and each partition splits it in two equal halves, whatever the input order. There is no bad-pivot worst case, and the cost does not depend on how the input is arranged.
* **Bound:** the recursion depth is ⌈log₂ n⌉. At each depth, the segments together contain n elements, and each element costs a constant number of operations (one `pb`/`pa` or `ra`, one restoring rotation, one push back, at most 3 per level). So at most about 3·n·⌈log₂ n⌉, i.e. **O(n log n)** operations. Measured: about 1.2·n·log₂ n on random inputs (5,584 operations for 500 numbers).
* **Space:** **O(log n)** recursion frames, plus an O(n) temporary rank array during normalization (freed before sorting).

### 5. Adaptive (`sort_adaptive.c`)

The disorder is measured first (section 1), then:

| Disorder | Strategy used | Complexity |
| :--- | :--- | :--- |
| < 0.2 | `sort_simple` | O(n²) |
| 0.2 ≤ disorder < 0.5 | `sort_medium` | O(n√n) |
| ≥ 0.5 | `sort_complex` | O(n log n) |

For **5 numbers or fewer** the adaptive mode does not use these regimes: with so few elements the constants dominate, so it pushes the smallest elements to b one by one (shortest rotation each time) until 3 remain, sorts those 3 with a fixed sequence, and pushes everything back. It needs at most 2 operations for 3 numbers and at most 10 for 5 numbers (checked on every permutation).

**Rationale for the thresholds.** The boundaries 0.2 and 0.5 and the target complexity of each regime are fixed by the subject. We kept them and chose, for each regime, the strategy that matches its class:

* *Low disorder → simple.* Most elements are already near their place, so each minimum is at or near the top of a and the extraction needs very few rotations, with no normalization step and O(1) extra memory (500 numbers with 5 adjacent swaps: 1,010 operations with simple, 1,988 with medium, 2,399 with complex).
* *Medium disorder → medium.* The window limits the distance of each move to about √n instead of n.
* *High disorder → complex.* Its cost is independent of the arrangement and grows as n log n, whereas the chunk method degrades as n grows (single random runs: 1,000 numbers, complex 12,655 vs medium 13,480; 2,000 numbers, 28,346 vs 38,366).

We also measured the average cost of each strategy per disorder range, on generated inputs (partial, local and block shuffles of a sorted list):

| Disorder | n=100 simple / medium / complex | n=500 simple / medium / complex |
| :--- | :--- | :--- |
| [0, 0.05) | **286** / 301 / 638 | 2,593 / **2,298** / 5,266 |
| [0.05, 0.2) | 571 / **413** / 683 | 9,141 / **2,338** / 4,974 |
| [0.2, 0.35) | 973 / **487** / 712 | 20,900 / **3,927** / 5,452 |
| [0.35, 0.5) | 1,068 / **532** / 688 | 19,737 / **4,390** / 5,045 |
| [0.5, 0.75) | **417** / 487 / 522 | 10,763 / **4,124** / 4,756 |

At these sizes medium is the cheapest strategy in most ranges, and simple only wins on very nearly sorted or reverse-like inputs. The crossover where complex becomes the best choice is beyond 500 numbers. We nevertheless keep the subject's regimes. A random permutation has a disorder close to 0.5, so for random inputs the adaptive mode picks medium or complex depending on the exact value, and both give results in the same range.

**Complexity of the adaptive strategy.** It runs exactly one of the three strategies, so its operation count is bounded by the bound of the regime selected (table below); the n ≤ 5 path is constant. The extra cost of the decision is the O(n²) CPU comparisons of the disorder metric, which produce no operations. Space is the space of the selected strategy.

### 6. Complexity summary (Push_swap operation model)

| Strategy | Operations (upper bound) | Extra space (beyond the n list nodes) |
| :--- | :--- | :--- |
| Simple | ≤ n(n+1)/4 + 2n → O(n²) | O(1) |
| Medium | ≤ n√n `ra` (push phase) + O(√n) per extraction (measured) → O(n√n) | O(n) temporary ranks, freed before sorting |
| Complex | ≈ 3·n·⌈log₂ n⌉ → O(n log n) | O(log n) recursion + O(n) temporary ranks |
| Adaptive | bound of the selected regime (constant for n ≤ 5) | that of the selected strategy |

### 7. Measured performance

Random inputs generated with `shuf` (30 runs for 100 numbers, 15 runs for 500 numbers), every output verified as sorted:

| Numbers | Strategy | Min | Average | Max |
| :--- | :--- | :--- | :--- | :--- |
| 100 | adaptive (default) | 576 | 685 | 779 |
| 100 | simple | 1,150 | 1,443 | 1,644 |
| 100 | medium | 562 | 593 | 625 |
| 100 | complex | 738 | 761 | 777 |
| 500 | adaptive (default) | 5,073 | 5,384 | 5,594 |
| 500 | simple | 31,072 | 32,430 | 33,914 |
| 500 | medium | 5,158 | 5,268 | 5,444 |
| 500 | complex | 5,558 | 5,584 | 5,611 |

The subject targets are: 100 numbers < 700 (excellent), < 1,500 (good), < 2,000 (pass); 500 numbers < 5,500 (excellent), < 8,000 (good), < 12,000 (pass). The default (adaptive) mode averages in the "excellent" range for both sizes, and its worst runs stay in the "good" range. `--simple` is an O(n²) baseline and is not meant to meet the 500-number targets.

---

## Team contributions

The project was written by exactly two learners. The split below follows the authorship of each file.

| Learner | Responsibilities | Files |
| :--- | :--- | :--- |
| **mabuhila** | Program entry point and `ft_atol`; argument parsing and validation (flags, integer syntax, `int` range and overflow, duplicates, error reporting); disorder metric; stack helpers and strategy dispatch; adaptive routing; `--bench` report; **complex strategy** (quicksort). | `main.c`, `parsing.c`, `parsing_utils.c`, `disorder.c`, `stack_utils.c`, `sort_adaptive.c`, `bench.c`, `bench_utils.c`, `sort_complex.c`, `complex_utils.c` |
| **rabushai** | The eleven stack operations and their primitives (swap, push, rotate, reverse rotate, with output and counters); **simple strategy** (min-extraction); **medium strategy** (sliding-window chunks) and its helpers. | `ops_primitives.c`, `ops_swap_push.c`, `ops_rotate.c`, `ops_reverse_rotate.c`, `sort_simple.c`, `sort_medium.c`, `medium_utils.c` |
| Shared | Common header (created by rabushai, extended by mabuhila), `Makefile`, this README. | `push_swap.h`, `Makefile`, `README.md` |

`ft_printf/` (with its embedded `libft/`) contains mabuhila's earlier 42 projects, reused as the allowed helper library.

Both learners are expected to understand and explain every part of the code base, not only their own modules.

---

## Resources

### Classic references

* Donald E. Knuth, *The Art of Computer Programming, Volume 3: Sorting and Searching*: selection sort, quicksort and partitioning, and inversions (the basis of the disorder metric).
* Thomas H. Cormen, Charles E. Leiserson, Ronald L. Rivest, Clifford Stein, *Introduction to Algorithms* (CLRS): asymptotic analysis, and the O(n²) and O(n log n) comparison sorts.
* 42 `push_swap` subject: instruction set, disorder specification, strategy flags and benchmark output format.
* `valgrind` documentation: memory-leak checks.

### Use of AI

AI tools were used as a technical reference and as a testing and review assistant. All architectural decisions and the code of the sorting strategies were written by the authors, who verified and understood everything they kept.

* **Debugging and edge-case analysis:** reviewing boundary conditions in argument parsing (`INT_MIN`/`INT_MAX` overflow, duplicate detection, flag precedence) and diagnosing compiler warnings (`-Werror=builtin-declaration-mismatch`). A review of the parser found that numbers of 2⁶⁴ or more wrapped around in `ft_atol` and were accepted; the two-line guard added in `main.c` was suggested by AI and applied by mabuhila.
* **Algorithm verification and benchmarking:** designing shell and script test suites to validate the disorder-threshold routing, check operation-count accounting in `--bench` (`stderr` vs `stdout` isolation), and run Valgrind memory-leak checks across all strategies. This included a reference checker, exhaustive tests on every permutation of up to 7 numbers, random benchmarks with 50, 100 and 500 numbers, and sanitizer-based fuzzing.
* **Documentation:** this README was drafted with AI assistance from the source code and the subject, then checked by the authors against the code and against the measured results reported above.
