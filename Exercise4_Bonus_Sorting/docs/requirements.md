# Requirements: Exercise 4 (Bonus), Tim Sort, Shell Sort and Bucket Sort

> **Purpose.** This is the specification the coding agent works from. It says *what* must
> be built and how the result is accepted. [`coding_standards.md`](coding_standards.md)
> and [`coding_style.md`](coding_style.md) say *how* to write it.

## 1. Assignment text

> Write a Tim sort, shell sort, and bucket sort algorithm to sort an array of integers.
> Please also document the complexity of each.

## 2. Functional requirements

| ID | Requirement |
|---|---|
| FR-1 | Provide `TimSort`, `ShellSort` and `BucketSort` in namespace `dsa`. Declare them in `include/bonus_sorting.h` and define them in `src/bonus_sorting.cpp`. |
| FR-2 | Each function takes a `std::vector<int>&` and sorts it **in place** into ascending (non-decreasing) order. |
| FR-3 | Afterwards the vector holds exactly the same values with the same multiplicities. |
| FR-4 | Every function handles: an empty array, a single element, duplicates, all-equal values, negative values, `INT_MIN` and `INT_MAX` (including both at once, the widest possible range), and already-sorted and reverse-sorted input. |
| FR-5 | **Document the complexity** (best, average and worst time, extra space, stability) of each algorithm in its header comment and in [`complexity.md`](complexity.md), with the reasoning behind each bound and timings measured on real runs. |
| FR-6 | A command-line program, `bonus_sort_demo`, runs any of the algorithms on a sample array, on numbers the user supplies, or as a timing benchmark. Its contract is in [`running.md`](running.md). |

## 3. Algorithm specifications

| Algorithm | Required strategy |
|---|---|
| Tim sort | Hybrid of merge sort and insertion sort, after CPython's `listsort`. Compute `minrun` from n. Find natural runs, reversing strictly descending ones. Extend short runs to `minrun` with binary insertion sort. Push runs on a stack, merging whenever the run-length invariants fail (checking the top four runs). Before each merge, skip the elements already in place at both ends. Merges are stable. No galloping mode (a documented simplification). |
| Shell sort | Gapped insertion sort with Knuth's gaps 1, 4, 13, 40, 121, … (h ← 3h + 1), from the largest gap below n/3 down to 1. |
| Bucket sort | Find min and max. Spread the values over n buckets of equal integer width covering [min, max], with the arithmetic done in 64 bits. Insertion-sort each bucket, then concatenate the buckets in order. |

## 4. Complexity targets (n = number of elements, k = number of buckets = n)

| Algorithm | Best | Average | Worst | Extra space | Stable |
|---|---|---|---|---|---|
| Tim sort | O(n) | O(n log n) | O(n log n) | O(n) | Yes |
| Shell sort (Knuth gaps) | O(n log n) | about O(n^1.25), measured (no proof known) | O(n^1.5) | O(1) | No |
| Bucket sort | O(n + k) | O(n + k) for evenly spread values | O(n²) when the values crowd into one bucket | O(n + k) | Yes |

The reasoning for each bound is in [`complexity.md`](complexity.md).

## 5. Non-functional requirements

| ID | Requirement |
|---|---|
| NFR-1 | ISO C++17, standard library only. Builds with a plain `make`. |
| NFR-2 | Zero compiler warnings under `-Wall -Wextra -Wpedantic -Wshadow -Wconversion`. |
| NFR-3 | No undefined behaviour, including no signed overflow in bucket sort: the tests pass under AddressSanitizer and UndefinedBehaviorSanitizer. |
| NFR-4 | All three sort 200,000 random integers well within a second. |

## 6. Public interface

```cpp
namespace dsa {
void TimSort(std::vector<int>& values);
void ShellSort(std::vector<int>& values);
void BucketSort(std::vector<int>& values);

namespace detail {
std::size_t ComputeMinRun(std::size_t n);   // exposed for unit tests
}  // namespace detail
}  // namespace dsa
```

## 7. Deliverables

```
Exercise4_Bonus_Sorting/
├── docs/            requirements, coding standards, coding style, Makefile guide,
│                    testing guide, running guide, complexity.md
├── include/bonus_sorting.h
├── src/bonus_sorting.cpp
├── src/main.cpp     (bonus_sort_demo)
├── tests/mini_test.h
├── tests/test_bonus_sorting.cpp
└── Makefile
```

## 8. Acceptance criteria

1. `make` builds `bin/bonus_sort_demo` and `bin/bonus_sort_tests` with zero warnings.
2. `make test` and `make sanitize` report every test passed.
3. `complexity.md` gives every bound in the table above with its reasoning, and timings
   measured with `bonus_sort_demo bench`.

## 9. Out of scope

Galloping mode in Tim sort, generic element types and comparators, parallel sorting.
