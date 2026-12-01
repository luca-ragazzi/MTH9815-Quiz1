# Requirements: Exercise 2, Max-Heap with `Add()`

> **Purpose.** This is the specification the coding agent works from. It says *what* must
> be built and how the result is accepted. [`coding_standards.md`](coding_standards.md)
> and [`coding_style.md`](coding_style.md) say *how* to write it.

## 1. Assignment text

> Write a max-heap class (with a left and right child). You just need to define the
> `Add()` method to add an element to the max-heap.

## 2. Interpretation and design decisions

| Question | Decision | Reason |
|---|---|---|
| What does "with a left and right child" mean? | The heap is a **tree of linked nodes**. Each node holds a value, a left child and a right child (plus a link to its parent). | It is the literal reading of the text. The textbook alternative, an array where the children of `i` are `2i+1` and `2i+2`, is mentioned in the header comment for comparison. |
| Which element type? | A class template `MaxHeap<T>`, tested mainly with `int`. | It costs nothing extra and works for any type with `operator<`. |
| "You just need to define `Add()`" | `Add()` is the only operation that changes the heap. The class also has read-only observers (`Max`, `Size`, `IsEmpty`, `ToVector`, `PrintTree`, `IsValid`). | Without them, `Add()` could be neither tested nor demonstrated. |

## 3. Functional requirements

| ID | Requirement |
|---|---|
| FR-1 | A class template `dsa::MaxHeap<T>`, header-only, in `include/max_heap.h`. |
| FR-2 | **Node-based.** Each node holds a value, an owning pointer to its left child, an owning pointer to its right child, and a non-owning pointer to its parent. |
| FR-3 | `void Add(T value)` inserts a value in **O(log n)**. Afterwards the tree is still *complete* (every level is full except possibly the last, which fills from the left) and still a *max-heap* (every parent ≥ its children). Duplicates are allowed. |
| FR-4 | `const T& Max() const` returns the largest element in O(1). It throws `std::out_of_range` if the heap is empty. |
| FR-5 | `Size()` and `IsEmpty()` run in O(1). |
| FR-6 | `ToVector()` returns the elements in level order (root first, then each level left to right) in O(n). `PrintTree(std::ostream&)` draws the tree sideways. |
| FR-7 | `IsValid()` checks all invariants in O(n): completeness, heap order, parent links, and that the node count equals `Size()`. |
| FR-8 | Value semantics. Copying makes an independent deep copy. Moving transfers the contents and leaves the source empty. |
| FR-9 | A command-line program, `heap_demo`, shows the heap after each `Add()`. Its contract is in [`running.md`](running.md). |

## 4. How `Add()` must work

1. If the heap is empty, the new node becomes the root.
2. Otherwise, the new node goes at level-order position `p = size + 1` (positions start at
   1 at the root, and the children of `k` are `2k` and `2k+1`). The binary digits of `p`
   after the leading `1` spell the path from the root: `0` = left, `1` = right. Walking
   the path to the parent at `p / 2` takes O(log n). The new node becomes that parent's
   left child if `p` is even and its right child if `p` is odd.
3. **Sift up:** while the new value is larger than its parent's value, swap the two values
   and move up one level. At most ⌊log₂ n⌋ swaps.

## 5. Non-functional requirements

| ID | Requirement |
|---|---|
| NFR-1 | ISO C++17, standard library only. Builds with a plain `make`. |
| NFR-2 | Zero compiler warnings under `-Wall -Wextra -Wpedantic -Wshadow -Wconversion`. |
| NFR-3 | No memory leaks and no undefined behaviour: the tests pass under AddressSanitizer and UndefinedBehaviorSanitizer. |
| NFR-4 | Ownership is automatic (`std::unique_ptr`). No raw `new` or `delete`. |
| NFR-5 | 100,000 additions finish well within a second. |

## 6. Public interface

```cpp
namespace dsa {
template <typename T>
class MaxHeap {
public:
    MaxHeap();                                    // empty heap
    MaxHeap(const MaxHeap&);                      // deep copy
    MaxHeap(MaxHeap&&) noexcept;                  // source left empty
    MaxHeap& operator=(const MaxHeap&);
    MaxHeap& operator=(MaxHeap&&) noexcept;
    ~MaxHeap();

    void Add(T value);                            // O(log n)

    const T& Max() const;                         // O(1), throws std::out_of_range if empty
    std::size_t Size() const noexcept;            // O(1)
    bool IsEmpty() const noexcept;                // O(1)
    std::vector<T> ToVector() const;              // level order, O(n)
    bool IsValid() const;                         // invariant check, O(n)
    void PrintTree(std::ostream& out) const;      // sideways drawing, O(n)
};
}  // namespace dsa
```

## 7. Deliverables

```
Exercise2_MaxHeap_Add/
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
2. `make test` and `make sanitize` report every test passed.
3. Adding 5, 3, 17, 10, 84, 19, 6, 22, 9 in that order gives the level order
   `84, 22, 19, 17, 10, 5, 6, 3, 9` (worked out by hand in the testing guide).

## 9. Out of scope

Removing elements (that is Exercise 3), min-heaps and custom comparators, thread safety.
