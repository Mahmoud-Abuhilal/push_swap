*This project has been created as part of the 42 curriculum by mabuhila, rabushai.*

## Description

`push_swap` is a C algorithmic project from the 42 curriculum whose goal is to sort a list of distinct integers in ascending order on **Stack A** using an auxiliary **Stack B** and a restricted set of stack operations (`sa`, `sb`, `ss`, `pa`, `pb`, `ra`, `rb`, `rr`, `rra`, `rrb`, `rrr`), while minimizing the total operation count.

The program measures input disorder before sorting, selects an appropriate algorithm (or executes a user-specified strategy flag), outputs the instruction sequence to `stdout`, and optionally reports performance diagnostics via `--bench`.

## Instructions

### Compilation

```bash
make
```

Standard Makefile rules are supported (`all`, `clean`, `fclean`, `re`), compiling with `-Wall -Wextra -Werror`.

### Execution

```bash
./push_swap [--simple | --medium | --complex | --adaptive] [--bench] <numbers...>
```

* Default strategy: `--adaptive`
* Accepts space-separated or single-string quoted integer arguments (`./push_swap 4 2 5 1` or `./push_swap "4 2 5 1"`).
* Prints `Error` to `stderr` on non-integer tokens, integer overflow, or duplicate values.
* With `--bench`, prints disorder percentage, active strategy, total operation count, and per-operation breakdown to `stderr`.

### Verification Example

```bash
ARG="4 67 3 87 23"; ./push_swap $ARG | ./checker_linux $ARG
```

## Algorithms & Justification

1. **Simple Sort (`--simple` — $O(n^2)$ Selection Sort):**
   Repeatedly locates the minimum element in Stack A, rotates it to the top via the shorter path (`ra` if `index <= size / 2`, otherwise `rra`), pushes it to Stack B (`pb`), and restores all elements to Stack A (`pa`). Chosen for minimal overhead on nearly sorted inputs.

2. **Medium Sort (`--medium` — $O(n\sqrt{n})$ Chunk Partitioning):**
   Normalizes values into ranks and partitions elements into $\approx \sqrt{n}$ value chunks pushed to Stack B, then pulls elements back to Stack A from largest to smallest using shortest-path rotations (`rb`/`rrb`). Balances scan cost and stack rotations on moderately disordered inputs.

3. **Complex Sort (`--complex` — $O(n \log n)$ Two-Stack Recursive Quicksort):**
   Normalizes inputs into contiguous ranks $[0, n - 1]$ so the exact median pivot (`min_rank + len / 2`) is computed in $O(1)$. Recursively partitions the top `len` elements of Stack A (`qsort_a`) and Stack B (`qsort_b`), using `rewind_stack` (`rra`/`rrb`) to restore kept elements above frozen lower-recursion subsegments (skipping rewinds when `rotated == stack_size`). Achieves $< 700$ ops for $n = 100$ and $< 5500$ ops for $n = 500$.

4. **Adaptive Strategy (`--adaptive` — Default):**
   * **$n \le 5$:** Fast path (`sort_under_five`) extracts minimums to Stack B until 3 elements remain, sorts the final 3 in $\le 2$ ops, and pushes back ($\le 8$ ops for $n = 5$).
   * **$\text{disorder} < 0.2$:** Dispatches to `sort_simple` ($O(n^2)$).
   * **$0.2 \le \text{disorder} < 0.5$:** Dispatches to `sort_medium` ($O(n\sqrt{n})$).
   * **$\text{disorder} \ge 0.5$:** Dispatches to `sort_complex` ($O(n \log n)$).

## Contributions

* **mabuhila:** Linked-list stack utilities, CLI argument parsing and validation, disorder ratio computation, adaptive routing (`sort_adaptive`), two-stack recursive Quicksort (`sort_complex`), and benchmark diagnostics (`--bench`).
* **rabushai:** primitive stack operations, simple sort (`sort_simple`), and medium chunk sort (`sort_medium`).

[Working Repository]{https://github.com/Mahmoud-Abuhilal/push_swap.git}

## Resources

* **References:**
  * Knuth, D. E. — *The Art of Computer Programming, Vol. 3: Sorting and Searching* (Quicksort partitioning and stack permutation bounds).
  * Cormen et al. — *Introduction to Algorithms (CLRS)* (Asymptotic analysis of $O(n^2)$ and $O(n \log n)$ sorting).
  * 42 Amman `push_swap` Subject Specification.
* **AI Usage:**
  * Used AI tools to review edge cases for small stacks ($n \le 5$), verify Norminette formatting constraints, and structure technical documentation in this `README.md`.