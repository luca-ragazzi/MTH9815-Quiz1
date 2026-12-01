# Coding Standards: Exercise 3, Max-Heap with Removal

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

## 9. Rules specific to Exercise 3

Exercise 3 extends the Exercise 2 heap, so every Exercise 2 rule still applies.

- **Representation.** The nodes are linked. Each `Node` owns its children through
  `std::unique_ptr<Node> left` and `right`, and keeps a raw, non-owning `Node* parent`.
  Do not store the heap in an array.
- **Shape invariant.** The tree is always *complete*. The node at level-order position `k`
  is found in O(log n) by following the binary digits of `k` from the root
  (0 = go left, 1 = go right). `Add()` uses this to reach position `size + 1`, and removal
  uses it to reach position `size`.
- **Order invariant.** Every parent's value is ≥ its children's values. Sift-up and
  sift-down swap *values*, not nodes.
- **Removal algorithm.** The only node that can be deleted without breaking completeness
  is the *last* one (position `size`). To remove any node:
  1. copy the last node's value into the node being removed,
  2. detach the last node,
  3. restore order at that position with sift-up *or* sift-down. Only one of the two can
     ever be needed: sift-up if the new value is larger than its parent, sift-down
     otherwise.

  If the node being removed *is* the last node, just detach it.
- **Search.** `Remove(value)` searches depth-first with an explicit stack. It skips any
  subtree whose root is smaller than `value`, because in a max-heap nothing below that
  root can equal `value`.
- **Errors.** `Max()` and `RemoveMax()` on an empty heap throw `std::out_of_range`.
  `Remove(value)` for a missing value returns `false` and leaves the heap unchanged.
- **Generic.** `MaxHeap<T>` is a header-only class template. `T` must be movable, and
  copyable if the heap is copied. Its `operator<` must be a strict weak ordering.
- **Special members (rule of five).** Copying makes a deep copy. Moving leaves the source
  empty. The defaulted destructor is safe because its recursion depth is the tree height.
- **Exception safety.** `Add()` gives the strong guarantee if allocation fails.
  `Remove(value)` allocates only its search stack, and does so before changing anything.
  After that point, removal gives the basic guarantee for a general `T`, and cannot fail
  for `T = int`.
- `IsValid()` checks every invariant (shape, order, parent links, size) in O(n). It exists
  for tests and debugging. Other member functions must not call it.
