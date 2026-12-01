# Requirements: Exercise 3, Max-Heap with Removal

> **Purpose.** This is the specification the coding agent works from. It says *what* must
> be built and how the result is accepted. [`coding_standards.md`](coding_standards.md)
> and [`coding_style.md`](coding_style.md) say *how* to write it.

## 1. Assignment text

> Modify the max-heap above to remove an element from the max-heap.

"The max-heap above" is the Exercise 2 class: a node-based `MaxHeap<T>` whose nodes have a
left and a right child, with `Add()`. This exercise starts from a copy of that class and
extends it, so the folder is self-contained.

## 2. Interpretation and design decisions

| Question | Decision | Reason |
|---|---|---|
| "Remove an element": the maximum, or any given element? | **Both.** `RemoveMax()` removes the root (the standard heap operation, used by priority queues and heap sort). `Remove(value)` removes one occurrence of any value. | The text supports either reading, and supporting both covers each of them. |
| Which copy is removed when the value appears more than once? | Whichever occurrence the search reaches first. | All copies are interchangeable. |
| What happens when the value is missing? | `Remove(value)` returns `false` and changes nothing. | Asking to remove a missing value is a normal question, not a programming error. |
| `RemoveMax()` on an empty heap? | It throws `std::out_of_range`. | There is no value to return. This matches `Max()`. |

## 3. Functional requirements

All Exercise 2 requirements carry over unchanged: a node-based class template, `Add()` in
O(log n), `Max()`, `Size()`, `IsEmpty()`, `ToVector()`, `PrintTree()`, `IsValid()`,
deep copy, and moves that leave the source empty. The new requirements are:

| ID | Requirement |
|---|---|
| FR-10 | `T RemoveMax()` removes and returns the largest element in **O(log n)**. It throws `std::out_of_range` if the heap is empty. |
| FR-11 | `bool Remove(const T& value)` removes one element equal to `value` and returns `true`, or returns `false` if there is none. Cost: O(n) to find the element, then O(log n) to restore order. |
| FR-12 | `bool Contains(const T& value) const` reports whether the value is present, in O(n). |
| FR-13 | After any removal, the tree is still complete and still a max-heap, `Size()` has dropped by one, and the other elements are untouched (the contents equal the old contents minus the one removed value). |
| FR-14 | `heap_demo` adds `remove <value>` and `pop` commands. Its contract is in [`running.md`](running.md). |

## 4. How removal must work

A complete tree can only lose its **last** node (level-order position `size`) and stay
complete. So removing the node `X`:

1. Find the last node `L` in O(log n), using the binary digits of `size` (0 = left,
   1 = right).
2. If `X` is `L`, detach `L` and stop.
3. Otherwise, copy `L`'s value into `X` and detach `L`.
4. Restore order at `X`. If its new value is larger than its parent's, **sift up**.
   Otherwise **sift down**: swap with the larger child while that child is larger. Only one
   of the two can be needed.

`RemoveMax()` applies these steps to the root, where only sift-down can happen.
`Remove(value)` first finds `X` with a depth-first search that skips any subtree whose root
is smaller than `value`. In a max-heap, nothing below a smaller root can equal `value`.

## 5. Non-functional requirements

| ID | Requirement |
|---|---|
| NFR-1 | ISO C++17, standard library only. Builds with a plain `make`. |
| NFR-2 | Zero compiler warnings under `-Wall -Wextra -Wpedantic -Wshadow -Wconversion`. |
| NFR-3 | No memory leaks and no undefined behaviour: the tests pass under AddressSanitizer and UndefinedBehaviorSanitizer. |
| NFR-4 | Ownership is automatic (`std::unique_ptr`). No raw `new` or `delete`. |

## 6. Public interface (additions to Exercise 2)

```cpp
T RemoveMax();                           // O(log n), throws std::out_of_range if empty
bool Remove(const T& value);             // O(n) search + O(log n) repair
bool Contains(const T& value) const;     // O(n)
```

## 7. Deliverables

```
Exercise3_MaxHeap_Remove/
├── docs/            requirements, coding standards, coding style, Makefile guide,
│                    testing guide, running guide
├── include/max_heap.h
├── src/main.cpp     (heap_demo)
├── tests/mini_test.h
├── tests/test_max_heap.cpp
└── Makefile
```

## 8. Acceptance criteria

1. `make` builds `bin/heap_demo` and `bin/heap_tests` with zero warnings.
2. `make test` and `make sanitize` report every test passed, including all the Exercise 2
   tests (no regressions).
3. Calling `RemoveMax()` until the heap is empty returns the elements in descending order.
4. Each worked removal example in the testing guide gives the hand-computed result.

## 9. Out of scope

Changing a key in place (increase/decrease-key), O(1) lookup of elements, thread safety.
