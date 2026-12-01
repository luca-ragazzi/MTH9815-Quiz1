# Requirements: Exercise 1, Sorting Algorithms

> **Purpose.** This is the specification the coding agent works from. It says *what* must
> be built and how the result is accepted. [`coding_standards.md`](coding_standards.md)
> and [`coding_style.md`](coding_style.md) say *how* to write it.

## 1. Assignment text

> Write bubble sort, insertion sort, selection sort, merge sort, heap sort, and quicksort
> algorithms to sort an array of integers.

## 2. Functional requirements

| ID | Requirement |
|---|---|
| FR-1 | Provide six functions in namespace `dsa`: `BubbleSort`, `InsertionSort`, `SelectionSort`, `MergeSort`, `HeapSort` and `QuickSort`. Declare them in `include/sorting.h` and define them in `src/sorting.cpp`. |
| FR-2 | Each function takes a `std::vector<int>&` (a dynamic array of integers) and sorts it **in place** into ascending (non-decreasing) order. |
| FR-3 | After the call, the vector holds exactly the same values as before, with the same multiplicities, in sorted order. Nothing is lost, duplicated or invented. |
| FR-4 | Every function handles: an empty array, a single element, duplicates, all-equal values, negative values, `INT_MIN` and `INT_MAX`, and already-sorted and reverse-sorted input. |
| FR-5 | Each function implements the algorithm it is named after. It must not delegate to a standard-library sort (see coding standards §9). |
| FR-6 | A command-line program, `sort_demo`, runs any of the algorithms on a sample array, on numbers the user supplies, or as a timing benchmark. Its contract is in [`running.md`](running.md). |

## 3. Algorithm specifications

| Algorithm | Required strategy |
|---|---|
| Bubble sort | Repeatedly swap adjacent out-of-order pairs. Stop early after a pass with no swaps. |
| Insertion sort | Grow a sorted prefix. Insert each new element by shifting larger elements one place right. |
| Selection sort | Repeatedly find the minimum of the unsorted suffix and swap it into place. |
| Merge sort | Top-down divide and conquer. Use one auxiliary buffer of n elements, allocated once per call. Merge stably, and skip the merge when the two halves are already in order. |
| Heap sort | Build a max-heap in place, bottom-up, in O(n). Then repeatedly swap the root to the end and sift down (iteratively). |
| Quick sort | Hoare partitioning with a median-of-three pivot. Recurse into the smaller part and loop over the larger one. |

## 4. Complexity targets (n = number of elements)

| Algorithm | Best | Average | Worst | Extra space | Stable |
|---|---|---|---|---|---|
| Bubble sort | O(n) | O(n²) | O(n²) | O(1) | Yes |
| Insertion sort | O(n) | O(n²) | O(n²) | O(1) | Yes |
| Selection sort | O(n²) | O(n²) | O(n²) | O(1) | No |
| Merge sort | O(n) (already sorted) | O(n log n) | O(n log n) | O(n) | Yes |
| Heap sort | O(n log n) | O(n log n) | O(n log n) | O(1) | No |
| Quick sort | O(n log n) | O(n log n) | O(n²) (rare with median-of-three) | O(log n) stack | No |

## 5. Non-functional requirements

| ID | Requirement |
|---|---|
| NFR-1 | ISO C++17, standard library only. Builds with a plain `make`. |
| NFR-2 | Zero compiler warnings under `-Wall -Wextra -Wpedantic -Wshadow -Wconversion`. |
| NFR-3 | No undefined behaviour: the tests pass under AddressSanitizer and UndefinedBehaviorSanitizer (`make sanitize`). |
| NFR-4 | Quick sort's recursion depth is O(log n) for every input. Merge and heap sort sort 200,000 elements well within a second. |
| NFR-5 | No global mutable state, so different vectors can be sorted on different threads at the same time. |

## 6. Public interface

```cpp
namespace dsa {
void BubbleSort(std::vector<int>& values);
void InsertionSort(std::vector<int>& values);
void SelectionSort(std::vector<int>& values);
void MergeSort(std::vector<int>& values);
void HeapSort(std::vector<int>& values);
void QuickSort(std::vector<int>& values);
}  // namespace dsa
```

## 7. Deliverables

```
Exercise1_Sorting/
├── docs/            requirements, coding standards, coding style, Makefile guide,
│                    testing guide, running guide
├── include/sorting.h
├── src/sorting.cpp
├── src/main.cpp     (sort_demo)
├── tests/mini_test.h
├── tests/test_sorting.cpp
└── Makefile
```

## 8. Acceptance criteria

1. `make` builds `bin/sort_demo` and `bin/sort_tests` with zero warnings.
2. `make test` reports every test passed.
3. `make sanitize` reports every test passed.
4. `./bin/sort_demo` prints the sorted sample array once per algorithm, and every result is
   correct.

## 9. Out of scope

Generic element types and custom comparators, descending order, parallel sorting.
