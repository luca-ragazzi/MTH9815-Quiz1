# Testing Guide: Exercise 2, Max-Heap with Add()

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
8. Test names say what is checked (`AddMatchesHandComputedLevelOrder`, not `Test7`).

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
[==========] 11 tests ran: 11 passed, 0 failed.
```

If an expectation fails, the failure is reported under its test. This is an illustration of
what a broken implementation would print:

```
[ RUN      ] AddMatchesHandComputedLevelOrder
    tests/test_max_heap.cpp:57: EXPECT_EQ(heap.ToVector(), expected[i]) failed
      actual:   {5, 3, 17}
      expected: {17, 3, 5}
    tests/test_max_heap.cpp:58: EXPECT_TRUE(heap.IsValid()) failed
[  FAILED  ] AddMatchesHandComputedLevelOrder
...
[==========] 11 tests ran: 10 passed, 1 failed.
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

**Structure.** A heap's output alone does not prove it is correct, so most tests also call
`IsValid()`. It checks the shape (complete tree), the order (parent ≥ child), the parent
links and the node count. Contents are checked against an independent model: the multiset
of values added, as a sorted `std::vector`.

### Hand-computed example (used by `AddMatchesHandComputedLevelOrder`)

Adding 5, 3, 17, 10, 84, 19, 6, 22, 9 in order (positions are level-order, root = 1):

| Add | Placed at | Sift-up swaps | Level order afterwards |
|---|---|---|---|
| 5 | 1 (root) | none | 5 |
| 3 | 2 (left of 5) | none | 5, 3 |
| 17 | 3 (right of 5) | 17↔5 | 17, 3, 5 |
| 10 | 4 (left of 3) | 10↔3 | 17, 10, 5, 3 |
| 84 | 5 (right of 10) | 84↔10, 84↔17 | 84, 17, 5, 3, 10 |
| 19 | 6 (left of 5) | 19↔5 | 84, 17, 19, 3, 10, 5 |
| 6 | 7 (right of 19) | none | 84, 17, 19, 3, 10, 5, 6 |
| 22 | 8 (left of 3) | 22↔3, 22↔17 | 84, 22, 19, 17, 10, 5, 6, 3 |
| 9 | 9 (right of 17) | none | **84, 22, 19, 17, 10, 5, 6, 3, 9** |

### Test cases

| Test | What it checks | Requirements |
|---|---|---|
| `NewHeapIsEmpty` | `Size() == 0`, `IsEmpty()`, `IsValid()`, empty `ToVector()` | FR-5, FR-7 |
| `MaxOnEmptyHeapThrows` | `Max()` throws `std::out_of_range` | FR-4 |
| `AddMatchesHandComputedLevelOrder` | The level order matches the table above after **every** add, starting from a single element | FR-3, FR-6 |
| `AddAscendingAndDescending` | Ascending input: every new value rises to the root (the longest sift-up path). Descending input: no swaps at all, so the level order equals the insertion order | FR-3 |
| `AddDuplicatesAndExtremes` | Duplicates, `INT_MIN`, `INT_MAX`, negatives and zero are all kept, and the heap stays valid | FR-3 |
| `InvariantsHoldAfterEveryRandomAdd` | 2,000 random adds (fixed seed). After each one: `IsValid()`, `Max()` equals the running maximum, `Size()` equals the count. At the end, the sorted `ToVector()` equals the sorted inputs: nothing lost or invented | FR-3, FR-4, FR-5, FR-6 |
| `LargeHeap` | 100,000 adds. The size is right and the heap is valid at the end | NFR-5 |
| `WorksWithOtherTypes` | `MaxHeap<std::string>` and `MaxHeap<double>` | FR-1 |
| `CopyIsDeepAndIndependent` | Adding to a copy leaves the original unchanged. Copy assignment, including self-assignment | FR-8 |
| `MoveLeavesSourceEmpty` | Move construction and move assignment. The source is empty and still usable | FR-8 |
| `PrintTreeDrawsSideways` | The exact text drawn for a three-node heap | FR-6 |

**Sanitizers.** `make sanitize` runs the same tests under AddressSanitizer, which would
report any leaked node or dangling parent pointer.
