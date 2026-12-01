# Testing Guide: Exercise 3, Max-Heap with Removal

> **Purpose.** These are the instructions for generating the unit tests for this exercise,
> and for running them. The tests *validate* the code (does it meet `requirements.md`?)
> and *verify* it (is it correct on every input, including the awkward ones?). The tests in
> `tests/` were generated from this file.

## 1. Framework: `mini_test`

The tests use `tests/mini_test.h`, a small header-only harness written for this project,
so they build with nothing more than a C++17 compiler: no GoogleTest or Catch2 to install.
Its macros copy GoogleTest's names, so porting the tests would mostly mean changing the
`#include`.

| Macro | Meaning |
|---|---|
| `TEST(Name) { ... }` | Defines a test case and registers it automatically |
| `EXPECT_TRUE(condition)` / `EXPECT_FALSE(condition)` | Records a failure if the condition is false / true |
| `EXPECT_EQ(actual, expected)` | Records a failure and prints both values if they differ (vectors are printed too) |
| `EXPECT_EQ_MSG(actual, expected, context)` | Same, with a context string (such as the algorithm's name) added to the message |
| `EXPECT_THROW(statement, ExceptionType)` | Records a failure unless `statement` throws `ExceptionType` |

A failed expectation prints its file and line, and the test keeps running, so one run shows
every failure. An exception escaping a test fails that test. `mini_test::RunAllTests()`
returns 0 when every test passes and 1 otherwise, so `make test` fails when any test fails.

## 2. Principles the generated tests must follow

1. **Trace every requirement.** Each functional requirement in `requirements.md` is covered
   by at least one test. The test plan in §5 names the requirement IDs.
2. **Edge cases first:** empty, one element, two elements, duplicates, all equal, negative
   and extreme values.
3. **Use an independent oracle.** Compare results against something trusted that is not
   the code under test: `std::sort`, `std::multiset`, or a hand-computed answer. The
   hand-computed answers also show that the oracle is being used correctly.
4. **Add randomized differential tests** to cover what hand-written cases miss. They must
   be **deterministic**: use `std::mt19937` with fixed seeds, so every failure reproduces.
5. **Check invariants, not only outputs.** When a data structure has invariants, check them
   after every operation.
6. **Keep the suite fast.** The whole suite runs in a few seconds, even under the
   sanitizers.
7. **Never weaken a test to make it pass.** A failing test means the code is wrong or the
   requirement is unclear. Fix the code, or ask.
8. Test names say what is checked (`RemoveLeafThatMustSiftUp`, not `Test7`).

## 3. Running the tests

```
make test        # normal build
make sanitize    # the same tests under AddressSanitizer + UndefinedBehaviorSanitizer
```

Each test prints a `RUN` line and an `OK` or `FAILED` line, and a summary closes the run:

```
[ RUN      ] NewHeapIsEmpty
[       OK ] NewHeapIsEmpty
[ RUN      ] MaxOnEmptyHeapThrows
[       OK ] MaxOnEmptyHeapThrows
...
[==========] 25 tests ran: 25 passed, 0 failed.
```

If an expectation fails, the failure is reported under its test. This is an illustration of
what a broken implementation would print:

```
[ RUN      ] RemoveLeafThatMustSiftUp
    tests/test_max_heap.cpp:212: EXPECT_EQ(heap.ToVector(), (std::vector<int>{100, 85, 90, 50, 45, 80})) failed
      actual:   {100, 50, 90, 85, 45, 80}
      expected: {100, 85, 90, 50, 45, 80}
    tests/test_max_heap.cpp:213: EXPECT_TRUE(heap.IsValid()) failed
[  FAILED  ] RemoveLeafThatMustSiftUp
...
[==========] 25 tests ran: 24 passed, 1 failed.
```

## 4. Adding a test

1. Add a test case to `tests/test_max_heap.cpp`:

   ```cpp
   TEST(DescriptiveName) {
       // Arrange: build the input.
       // Act: call the code under test.
       // Assert:
       EXPECT_EQ(actual, expected);
   }
   ```

2. Run `make test`. Registration is automatic, so there is no list to update.

## 5. Test plan for this exercise

**Structure.** The suite keeps every Exercise 2 test (regression: `Add()` must still work)
and adds the removal tests. Every test calls `IsValid()` after each change. The randomized
test checks the heap against a `std::multiset` model, which is an independent
implementation of the same abstract container.

### Hand-computed removal examples

Positions are level-order (root = 1). Each heap below is built by adding its values in
level order, which already satisfies the heap order, so no sift-up happens while building.

| Test | Heap before | Operation | What happens | Heap after |
|---|---|---|---|---|
| `RemoveMaxHandComputed` | 84, 22, 19, 17, 10, 5, 6, 3, 9 | `RemoveMax()` returns 84 | The last value (9) moves to the root and sifts down: 9↔22, then 9↔17 | 22, 17, 19, 9, 10, 5, 6, 3 |
| `RemoveLastNode` | 100, 50, 90, 40, 45, 80, 85 | `Remove(85)` | 85 is the last node, so it is simply detached | 100, 50, 90, 40, 45, 80 |
| `RemoveLeafThatMustSiftUp` | 100, 50, 90, 40, 45, 80, 85 | `Remove(40)` | The last value (85) moves to position 4. It is larger than its new parent (50), so it **sifts up**: 85↔50 | 100, 85, 90, 50, 45, 80 |
| `RemoveInternalNodeThatMustSiftDown` | 100, 90, 80, 70, 60, 50, 40 | `Remove(90)` | The last value (40) moves to position 2 and **sifts down**: 40↔70 | 100, 70, 80, 40, 60, 50 |
| `RemoveRootByValue` | 100, 90, 80, 70, 60, 50, 40 | `Remove(100)` | 40 moves to the root and sifts down: 40↔90, then 40↔70 | 90, 70, 80, 40, 60, 50 |

`RemoveLeafThatMustSiftUp` covers the case that is easy to get wrong: a value moved into a
hole can need to go **up**, not down.

### Test cases

| Test | What it checks | Requirements |
|---|---|---|
| *All Exercise 2 tests* | `Add()`, observers, copy and move (regression) | FR-1 to FR-8 |
| `RemoveMaxOnEmptyHeapThrows` | `RemoveMax()` throws `std::out_of_range` | FR-10 |
| `RemoveMaxFromSingleElementHeap` | The heap becomes empty and valid, with the root released | FR-10, FR-13 |
| `RemoveMaxHandComputed` | The table above | FR-10, FR-13 |
| `RemoveMaxReturnsDescendingOrder` | 2,000 random values. Calling `RemoveMax()` until empty yields them sorted in descending order. Valid after every step | FR-10, FR-13 |
| `RemoveLastNode`, `RemoveLeafThatMustSiftUp`, `RemoveInternalNodeThatMustSiftDown`, `RemoveRootByValue` | The table above | FR-11, FR-13 |
| `RemoveMissingValueReturnsFalse` | Missing values (above the max, below the min, in between, and on an empty heap) return `false` and change nothing | FR-11 |
| `RemoveOneOfSeveralDuplicates` | Exactly one copy is removed and the others remain | FR-11, FR-13 |
| `ContainsFindsEveryElement` | Every inserted value is found. Values never inserted are not | FR-12 |
| `RandomOperationsMatchMultisetModel` | 5,000 random add, remove, remove-missing and `RemoveMax` operations, checked against `std::multiset` after each one (size, max, contents, validity) | FR-10 to FR-13 |
| `RemoveUntilEmptyThenReuse` | A heap emptied by removals works normally again | FR-13 |
| `CopyIsIndependentAfterRemove` | Removing from a copy leaves the original unchanged | FR-8 |
