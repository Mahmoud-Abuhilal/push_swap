*This project has been created as part of the 42 curriculum by mabuhila, rabushai*

# push_swap

## Description

**push_swap** is an algorithmic sorting project in C from the 42 curriculum. The objective is to sort a list of unique integers stored in **Stack A** in ascending order using an auxiliary **Stack B** and a restricted set of stack operations (`sa`, `sb`, `ss`, `pa`, `pb`, `ra`, `rb`, `rr`, `rra`, `rrb`, `rrr`), while minimizing the total number of operations.

Rather than relying on a single sorting routine, this implementation measures the initial **disorder ratio** of the input stack—defined as the proportion of inverted pairs $(i < j \text{ where } a_i > a_j)$ relative to all $\binom{n}{2}$ pairs—and dynamically dispatches the input across three complexity tiers ($O(n^2)$, $O(n\sqrt{n})$, and $O(n \log n)$), alongside CLI flags to force specific strategies and output detailed performance benchmarks (`--bench`) to `stderr`.

### Team Contributions

* **`mabuhila`**: Program entry point (`main`), CLI flag and integer input parsing/validation, duplicate and `INT_MIN`/`INT_MAX` overflow checks, disorder metric calculation, adaptive strategy routing, `--bench` diagnostics reporting, and the $O(n \log n)$ complex sort (`sort_complex`).
* **`rabushai`**: Stack primitive operations, memory and stack utilities, the $O(n^2)$ simple sort (`sort_simple`), and the $O(n\sqrt{n})$ medium chunk sort (`sort_medium`).

---

## Instructions

### Compilation

Clone the repository and build the `push_swap` executable using `make`:

```bash
make
```

Additional `Makefile` rules:

```bash
make clean   # Remove object files
make fclean  # Remove object files and the push_swap binary
make re      # Rebuild the project from scratch
```

### Execution

Pass a list of unique integers as separate arguments or as a single space-delimited string:

```bash
./push_swap 7 2 5 1 6 3 4
./push_swap "7 2 5 1 6 3 4"
```

#### Strategy & Benchmark Flags

| Flag | Description |
| :--- | :--- |
| `--adaptive` | *(Default)* Automatically selects the sorting strategy based on initial stack disorder. |
| `--simple` | Forces the $O(n^2)$ selection-based sorting algorithm. |
| `--medium` | Forces the $O(n\sqrt{n})$ chunk-based sorting algorithm. |
| `--complex` | Forces the $O(n \log n)$ bottom-up merge sort algorithm. |
| `--bench` | Outputs disorder percentage, chosen strategy, total operations, and per-operation counts to `stderr` (`fd 2`). |

#### Verification with `checker_linux`

Because `--bench` writes strictly to `stderr`, `stdout` remains clean for piping into the evaluation checker:

```bash
ARG=$(shuf -i 1-5000 -n 500 | tr '\n' ' ')
./push_swap --bench $ARG 2> bench.txt | ./checker_linux $ARG
cat bench.txt
```

---

## Algorithms & Technical Justification

### 1. Adaptive Routing (`--adaptive`)

Before sorting begins, `compute_disorder` evaluates the exact fraction of out-of-order element pairs in Stack A:

$$\text{Disorder} = \frac{\text{Number of inverted pairs}}{\frac{n(n - 1)}{2}}$$

* **$\text{Disorder} < 20\%$ $\rightarrow$ Simple ($O(n^2)$):** Nearly sorted inputs contain very few misplaced elements, so targeted minimum extraction avoids the structural overhead of partitioning or multi-pass merging.
* **$20\% \le \text{Disorder} < 50\%$ $\rightarrow$ Medium ($O(n\sqrt{n})$):** Moderately disordered inputs benefit from range-based chunk partitioning without paying full $O(n \log n)$ multi-pass merge overhead.
* **$\text{Disorder} \ge 50\%$ $\rightarrow$ Complex ($O(n \log n)$):** Heavily shuffled or reverse-ordered inputs require guaranteed logarithmic-depth partitioning to keep operation counts bounded as $n$ scales.

### 2. Simple Sort — Min-Extraction Selection Sort ($O(n^2)$)

* **Mechanism:** Repeatedly locates the smallest remaining element in Stack A, rotates it to the top via the shortest path (`ra` if `pos <= size / 2`, otherwise `rra`), and pushes it to Stack B (`pb`). Once Stack A is emptied, all elements are pushed back (`pa`) in ascending order.
* **Justification:** Requires $O(1)$ auxiliary metadata, handles tiny stacks ($n \le 5$) and near-sorted sequences with minimal rotation overhead, and uses bidirectional rotation to cut worst-case scan moves in half.

### 3. Medium Sort — Sliding-Window Chunk Partitioning ($O(n\sqrt{n})$)

* **Mechanism:** Elements are normalized to ranks $[0, n - 1]$ (`medium_normalize`) and partitioned using a sliding window of width $\lceil\sqrt{n}\rceil$ (`int_sqrt(size)`). As elements are scanned in Stack A, any element with `rank <= pushed` is pushed to Stack B and rotated to the bottom (`pb` + `rb`), while elements within `pushed < rank <= pushed + chunk` are pushed directly onto the top of Stack B (`pb`), incrementing `pushed` each time. Once Stack A is empty, Stack B holds a pre-ordered hourglass distribution that is extracted back to Stack A in descending rank order (`pa`) via shortest-path rotations (`rb` vs. `rrb`).
* **Justification:** Advancing a $\lceil\sqrt{n}\rceil$-wide sliding window bounds both the scan distance in Stack A and the maximum extraction distance in Stack B to $O(\sqrt{n})$ per element, yielding ~600 operations for $n = 100$ and ~5,100–5,200 operations for $n = 500$.

### 4. Complex Sort — Bottom-Up Merge Sort ($O(n \log n)$)

* **Mechanism:** Elements are mapped to normalized ranks $[0, n - 1]$. An initial presort pass groups elements into small ordered runs (`block_size = 4`), followed by iterative bottom-up merge passes that double `block_size` each round ($4 \rightarrow 8 \rightarrow 16 \rightarrow \dots \ge n$) by splitting adjacent runs across Stack A and Stack B and merging them in sorted order.
* **Justification:** Bottom-up merge sort guarantees strict $O(n \log n)$ worst-case time complexity regardless of input permutation, requires no recursion stack, and aligns naturally with sequential two-stack stream merging (`pa`/`pb` and `ra`/`rb`).

---

## Resources

### Classic References

* Donald E. Knuth, *The Art of Computer Programming, Volume 3: Sorting and Searching* — Selection sort, merge sort, and inversion metrics.
* Thomas H. Cormen et al., *Introduction to Algorithms (CLRS)* — Asymptotic analysis of $O(n^2)$ and $O(n \log n)$ comparison sorts.
* 42 `push_swap` Subject Documentation — Stack operation rules, disorder calculation specification, and benchmark output format.

### Use of AI

AI tools were used strictly as a technical reference and debugging assistant during development, with all architectural decisions, code implementation, and verification performed by the authors:

* **Debugging & Edge-Case Analysis:** Reviewing boundary conditions in argument parsing (`INT_MIN`/`INT_MAX` overflow, duplicate detection, and flag precedence) and diagnosing compiler warnings (`-Werror=builtin-declaration-mismatch`).
* **Algorithm Verification & Benchmarking:** Designing shell test suites to validate disorder threshold routing, verify operation-count accounting in `--bench` (`stderr` vs. `stdout` isolation), and run Valgrind memory-leak checks across all sorting modes.
