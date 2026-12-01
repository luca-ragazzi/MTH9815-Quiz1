# Coding Standards: Exercise 4, Tim, Shell and Bucket Sort

> **Purpose.** This file tells the coding agent (and any human contributor) how to write
> *effective* C++ for this exercise: code that is correct, safe and efficient.
> [`coding_style.md`](coding_style.md) covers how the code should *look*.
> [`requirements.md`](requirements.md) says *what* to build. If a request conflicts with
> these files, follow the files and point out the conflict.

## 1. Language and toolchain

- Target ISO **C++17** (`-std=c++17`). Use the standard library only: no Boost, no
  third-party code.
- The code must compile with **zero warnings** under
  `-Wall -Wextra -Wpedantic -Wshadow -Wconversion` with both Clang and GCC. Fix the cause of
  a warning. Never silence it with a pragma, or with a cast that hides a real conversion
  problem.
- The code must run clean under AddressSanitizer and UndefinedBehaviorSanitizer
  (`make sanitize`).

## 2. Correctness first

- **No undefined behaviour.** In particular:
  - Never read or write outside a container's bounds. Check every index at the loop
    boundaries: empty input, one element, first and last element.
  - Use `std::size_t` for sizes and indices. Write loops so an unsigned index never wraps
    below zero. For example, write `for (std::size_t i = n; i-- > 0;)`, or test `j > 0`
    before using `j - 1`.
  - Compute midpoints as `low + (high - low) / 2`, never `(low + high) / 2`.
  - Avoid signed overflow. When the difference of two `int`s can exceed the `int` range
    (for example `max - min` over the full range), compute it in `std::int64_t`.
- Design for the degenerate inputs up front: empty, single element, all equal, already
  sorted, reverse sorted, extreme values (`INT_MIN`, `INT_MAX`).
- Order elements with `operator<` only, so a strict weak ordering is all the code needs.
  Where equality matters, use `!(a < b) && !(b < a)`.
- Prefer the simple, well-known form of each algorithm over a clever one. A reader should
  be able to check every function against a textbook description.

## 3. Interfaces

- Pass containers the function modifies by non-const reference (`std::vector<int>&`).
  Pass read-only arguments by `const&`, or by value for cheap types such as `int`.
- Mark a function `noexcept` only when that documents a real guarantee (move operations,
  size queries).
- Mark observers `[[nodiscard]]` when ignoring their result is almost certainly a bug.
- Make every member function that does not modify the object `const`.
- Keep public headers minimal. Helpers go in an unnamed namespace in the `.cpp` file, or in
  a `private` section or `detail` namespace for templates.
- Document every public function in its header: what it does, its preconditions, its
  complexity, and what happens on bad input.

## 4. Resource management

- Use RAII for every resource. No raw `new`/`delete` and no `malloc`/`free`. Owning
  pointers are `std::unique_ptr`. Raw pointers are allowed only as non-owning observers,
  such as a child node's pointer to its parent.
- Follow the rule of zero. If a class must manage ownership itself, follow the rule of five:
  define (or explicitly `= delete`) all five special members, with consistent semantics.
- Leave a moved-from object valid, and document its state (for example, "empty").

## 5. Error handling

- Report contract violations on public APIs with standard exceptions (`std::out_of_range`,
  `std::invalid_argument`) and a clear message. Never return garbage or crash.
- A function that can only fail by running out of memory (such as a sorting function) must
  not throw anything else.
- When it is not obvious, state each mutating operation's exception-safety guarantee
  (basic, strong or nothrow).
- Demo programs validate all user input (with `std::from_chars`, never `atoi`), print
  errors to `std::cerr`, and return a non-zero exit code on failure.

## 6. Performance

- Meet the time and space complexity stated in `requirements.md`. Do not add hidden
  passes or copies.
- Allocate auxiliary memory once per call, not once per recursive step.
- Use recursion only when its depth is O(log n). Otherwise use a loop or an explicit stack.
- Do not optimise beyond the requirements at the expense of clarity. A recognisable
  textbook algorithm is worth more here than a micro-optimised one.

## 7. Headers and dependencies

- Every header has an include guard named `DSA_<FILE_NAME>_H` and is self-contained: it
  compiles when included first.
- Include what you use. Do not rely on transitive includes.
- Never write `using namespace` in a header. In `.cpp` files, prefer explicit `std::`.
- All project code lives in namespace `dsa`.
- No global mutable state.

## 8. Definition of done

The agent must complete this checklist before reporting the work as finished:

1. `make` builds with zero warnings.
2. `make test` passes.
3. `make sanitize` passes.
4. Every public function is documented in its header and covered by at least one test.
5. All acceptance criteria in `requirements.md` are met, and the sample output in
   `running.md` matches what the program really prints.

## 9. Rules specific to Exercise 4

- Write every algorithm by hand. Do not call `std::sort`, `std::stable_sort` or any other
  standard sorting algorithm. `std::swap` and `std::minmax_element` are allowed.
- **Tim sort** follows the reference design (CPython's `listsort`, Java's `TimSort`):
  - `minrun` is computed from n so that n / minrun is a power of two or slightly less than
    one. That gives 32 ≤ minrun ≤ 64 when n ≥ 64. When n < 64 the whole array becomes one
    run.
  - Natural runs are found left to right. A *strictly* descending run is reversed in place;
    requiring strictness keeps the sort stable.
  - A run shorter than minrun is extended to minrun with binary insertion sort.
  - Runs are kept on a stack and merged whenever the invariants
    `len[i-2] > len[i-1] + len[i]` and `len[i-1] > len[i]` fail. Check the top **four**
    runs, not just three. That is the fix for the invariant bug found by de Gouw et al.
    (2015).
  - Before each merge, binary-search for the elements already in place at both ends and
    skip them. On ties, take from the left run, to keep the sort stable.
  - Galloping mode is out of scope. Document this simplification.
- **Shell sort** uses Knuth's gap sequence 1, 4, 13, 40, … (h ← 3h + 1). For each gap, from
  largest to smallest, it runs a gapped insertion sort.
- **Bucket sort** uses n buckets that split [min, max] into integer ranges of equal width.
  Compute the range and each bucket index in `std::int64_t`, because `INT_MAX - INT_MIN`
  overflows `int`. Sort each bucket with insertion sort, then concatenate the buckets in
  order.
- Internal helpers stay in an unnamed namespace in the `.cpp` file. The one exception is
  `detail::ComputeMinRun`, which the header exposes so it can be unit-tested.
- Document each algorithm's best, average and worst time, its extra space, and whether it
  is stable, both in the header and in [`complexity.md`](complexity.md).
