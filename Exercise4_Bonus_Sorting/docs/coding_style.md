# Coding Style: Exercise 4, Tim, Shell and Bucket Sort

> **Purpose.** This file says how the code must *look*, so every file reads as if one
> person wrote it. It is based on the
> [Google C++ Style Guide](https://google.github.io/styleguide/cppguide.html), with the
> deviations listed in §8. [`coding_standards.md`](coding_standards.md) covers correctness
> and design. This file covers presentation only.

## 1. Files

- Headers go in `include/`, implementation and the demo `main.cpp` in `src/`, tests in
  `tests/`.
- File names are `lower_snake_case`. Headers end in `.h`, sources in `.cpp`. A test file
  is named `test_<component>.cpp`.
- Every file starts with a comment block giving the file name, a one-line purpose and the
  exercise it belongs to.

## 2. Naming

| Entity | Convention | Example |
|---|---|---|
| Classes, structs, type aliases | `PascalCase` | `MaxHeap`, `Node` |
| Functions and methods | `PascalCase` | `BubbleSort`, `Add`, `RemoveMax` |
| Variables and parameters | `lower_snake_case` | `min_index`, `bucket_count` |
| Private data members | `lower_snake_case_` (trailing underscore) | `root_`, `size_` |
| Public struct fields | `lower_snake_case` (no underscore) | `value`, `left` |
| Constants (`constexpr`/`const` at namespace or class scope) | `k` + `PascalCase` | `kMinMerge` |
| Namespaces | `lower_snake_case` | `dsa`, `detail` |
| Template parameters | `PascalCase`, usually one word | `T` |
| Macros (test harness only) | `UPPER_SNAKE_CASE` | `EXPECT_EQ` |

Names describe purpose (`pivot`, `run_length`, not `x`, `tmp2`). Single letters are
acceptable only as indices in short loops (`i`, `j`).

## 3. Formatting

- Indent with **4 spaces**. No tabs, except in Makefile recipes.
- Lines are at most **100 columns**.
- Opening braces go on the same line as the statement or function signature:
  `if (done) {`, `void Add(T value) {`.
- **Always use braces** for `if`/`else`/`for`/`while` bodies, even one-line bodies.
- One statement per line and one variable per declaration.
- Put a space after keywords (`if (`, `for (`, `while (`), around binary operators and
  after commas. No space just inside parentheses.
- `*` and `&` attach to the type: `int* data`, `const Node& node`.
- `public:` and `private:` line up with the `class` keyword.
- Namespace contents are not indented. Close a namespace with `}  // namespace dsa`.
- Separate functions with one blank line. Within a function, use blank lines to group
  related lines into "paragraphs".

## 4. Comments

- Header comments are the documentation. Directly above each public function, say what it
  does, its complexity, and how it behaves on bad input.
- Implementation comments explain *why*, not *what*: invariants, non-obvious index
  arithmetic, the reason for a choice. Do not narrate obvious code.
- Use `//` comments only.
- Leave no commented-out code and no `TODO`s in submitted code.

## 5. Declarations and expressions

- Declare variables in the narrowest scope, initialise them where they are declared, and
  make them `const` when they do not change.
- Use `auto` only when the type is obvious from the right-hand side, or for iterators and
  structured bindings.
- Prefer range-based `for` when the index is not needed.
- Write `nullptr`, never `NULL` or `0`, for pointers.
- Use `static_cast` and friends, never C-style casts.
- Write `std::size_t` and `<cstdint>` types with the `std::` prefix.
- Prefer pre-increment (`++i`).

## 6. Include order

Separate the groups with a blank line and sort each group alphabetically:

1. The related header (in a `.cpp` file, or the header under test in a test file)
2. C++ standard library headers
3. Other project headers (for example `mini_test.h`)

## 7. Classes

- `public` section first, then `private`. Within a section the order is: types,
  constructors and destructor, assignment operators, mutators, observers, data members.
- Initialise data members with default member initialisers where possible
  (`std::size_t size_ = 0;`).
- Single-argument constructors are `explicit`.
- Trivial one-line accessors may be defined inside the class. Longer member functions of a
  class template are defined after the class, in the same header.

## 8. Deviations from the Google style guide

| Google says | We do | Why |
|---|---|---|
| 2-space indent, 80 columns | 4-space indent, 100 columns | Nested algorithm loops are easier to read |
| No exceptions | Standard exceptions for contract violations | The standard library already uses them, and they give clear errors |
| Order includes as C system headers, then C++ standard headers | One standard-library group | The project uses no C system headers |

## 9. Names used in Exercise 4

| Item | Name |
|---|---|
| Header and source | `include/bonus_sorting.h`, `src/bonus_sorting.cpp` |
| Demo program | `src/main.cpp`, built as `bin/bonus_sort_demo` |
| Tests | `tests/test_bonus_sorting.cpp` and `tests/mini_test.h`, built as `bin/bonus_sort_tests` |
| Public functions | `dsa::TimSort`, `dsa::ShellSort`, `dsa::BucketSort`; `dsa::detail::ComputeMinRun` (exposed for tests) |
| Parameter of every sort | `values` (the vector being sorted) |
| Internal helpers | In an unnamed namespace in `bonus_sorting.cpp`: class `TimSorter` (run stack and merge buffer), struct `Run`, `BinaryInsertionSort`, `CountRunAndMakeAscending`, `ReverseRange`, `UpperBound`, `LowerBound`, `InsertionSort` |
| Constants | `kMinMerge` (64) |
