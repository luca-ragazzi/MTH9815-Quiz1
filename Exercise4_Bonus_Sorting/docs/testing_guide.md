# Testing Guide: Exercise 4, Tim, Shell and Bucket Sort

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
8. Test names say what is checked (`TimSortNonStrictDescendingRuns`, not `Test7`).

## 3. Running the tests

```
make test        # normal build
make sanitize    # the same tests under AddressSanitizer + UndefinedBehaviorSanitizer
```

Each test prints a `RUN` line and an `OK` or `FAILED` line, and a summary closes the run:

```
[ RUN      ] EmptyArray
[       OK ] EmptyArray
[ RUN      ] SingleElement
[       OK ] SingleElement
...
[==========] 20 tests ran: 20 passed, 0 failed.
```

If an expectation fails, the failure is reported under its test. This is an illustration of
what a broken implementation would print:

```
[ RUN      ] KnownExample
    tests/test_bonus_sorting.cpp:78: EXPECT_EQ(values, expected) failed [TimSort]
      actual:   {-3, 0, 1, 2, 5, 6, 5, 9}
      expected: {-3, 0, 1, 2, 5, 5, 6, 9}
[  FAILED  ] KnownExample
...
[==========] 20 tests ran: 19 passed, 1 failed.
```

## 4. Adding a test

1. Add a test case to `tests/test_bonus_sorting.cpp`:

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

**Structure.** As in Exercise 1, a table of `{name, function pointer}` pairs runs every
general test against all three algorithms, with `std::sort` as the oracle. Tests aimed at
one algorithm's weak spots follow the general ones.

| Test | What it checks | Requirements |
|---|---|---|
| `EmptyArray`, `SingleElement`, `TwoElements` | The smallest inputs | FR-4 |
| `KnownExample` | `{5,2,9,1,5,6,-3,0}` becomes the hand-computed `{-3,0,1,2,5,5,6,9}` | FR-2, FR-3 |
| `SortsInPlace` | The vector's storage is the same before and after | FR-2 |
| `AlreadySortedReverseSortedAllEqual` | Classic patterns: ascending, descending, and 300 equal values | FR-4 |
| `ManyDuplicates`, `NegativeAndPositiveValues`, `ExtremeValues` | Value distributions | FR-3, FR-4 |
| `EverySmallSizeRandomized` | Every size from 0 to 64, five seeds each | FR-2, FR-3 |
| `LargeRandomArray` | 3,000 values over the full `int` range | FR-2, FR-3 |
| `LargeInputs` | 200,000 random, sorted and reversed values, for all three algorithms | NFR-4 |
| `ComputeMinRunMatchesReference` | n < 64 gives n. Hand-checked values: 64→32, 65→33, 127→64, 128→32, 1000→63. For every n from 64 to 100,000, the result lies in [32, 64] | Tim sort spec |
| `TimSortNaturalRuns` | Concatenated ascending runs of random lengths, descending runs, alternating runs, and "almost sorted" input (sorted with a few swaps) | FR-2 |
| `TimSortSizesAroundMinRunBoundaries` | n = 63, 64, 65, 127, 128, 129, 1000, 4097: off-by-one errors at the run boundaries | FR-2 |
| `TimSortNonStrictDescendingRuns` | `5,5,4,4,3,3,…`: equal neighbours must not be treated as "descending" (that would break stability) | FR-2 |
| `TimSortMergeStress` | 100,000 elements built from runs of very uneven lengths, which exercises the run-stack invariants and the merges | FR-2 |
| `BucketSortFullIntRange` | Random values spanning `INT_MIN`…`INT_MAX`. Checks the 64-bit range and index arithmetic (no overflow) | FR-4, NFR-3 |
| `BucketSortSkewedDistribution` | 2,999 values in [0, 100] plus one `INT_MAX`, which puts almost everything into one bucket (the worst case) | FR-2 |
| `BucketSortTwoDistinctExtremes` | Only `INT_MIN` and `INT_MAX`, repeated | FR-4 |

**Complexity claims** are not unit-tested, because timing assertions are flaky. The
reasoning behind each bound is in [`complexity.md`](complexity.md).
