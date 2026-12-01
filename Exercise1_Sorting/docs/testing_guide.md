# Testing Guide: Exercise 1, Sorting Algorithms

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
8. Test names say what is checked (`EverySmallSizeRandomized`, not `Test7`).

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
[==========] 16 tests ran: 16 passed, 0 failed.
```

If an expectation fails, the failure is reported under its test. This is an illustration of
what a broken implementation would print:

```
[ RUN      ] KnownExample
    tests/test_sorting.cpp:84: EXPECT_EQ(values, expected) failed [QuickSort]
      actual:   {0, -3, 1, 2, 5, 5, 6, 9}
      expected: {-3, 0, 1, 2, 5, 5, 6, 9}
[  FAILED  ] KnownExample
...
[==========] 16 tests ran: 15 passed, 1 failed.
```

## 4. Adding a test

1. Add a test case to `tests/test_sorting.cpp`:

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

**Structure.** Every test runs all six algorithms. A table of
`{name, function pointer}` pairs lets one helper, `ExpectAllSortCorrectly(input)`, sort a
copy of the input with each algorithm and compare it with `std::sort`. The algorithm's name
goes into the failure message, so a failure points straight at the broken algorithm.

| Test | What it checks | Requirements |
|---|---|---|
| `EmptyArray` | `{}` stays `{}` (no out-of-bounds access on size 0) | FR-4 |
| `SingleElement` | `{42}` is unchanged | FR-4 |
| `TwoElements` | `{2,1}`, `{1,2}`, `{7,7}`: the smallest non-trivial cases | FR-4 |
| `KnownExample` | `{5,2,9,1,5,6,-3,0}` becomes the hand-computed `{-3,0,1,2,5,5,6,9}` | FR-2, FR-3 |
| `SortsInPlace` | The vector's storage (`data()`) is the same before and after: no hidden replacement | FR-2 |
| `AlreadySorted` | 1…200 ascending (the best case for bubble, insertion and merge sort) | FR-4 |
| `ReverseSorted` | 200…1 descending (the worst case for the quadratic sorts) | FR-4 |
| `AllEqual` | 200 copies of 7 (checks partitioning on equal keys) | FR-4 |
| `ManyDuplicates` | 500 random values in [0, 5] | FR-3, FR-4 |
| `NegativeAndPositiveValues` | 500 random values in [−1000, 1000] | FR-4 |
| `ExtremeValues` | `INT_MAX`, `INT_MIN`, 0, ±1, with repeats | FR-4 |
| `OrganPipe` | Ascending then descending (`0,1,…,99,99,…,0`), a classic bad case for naive pivots | FR-2 |
| `SawTooth` | `i % 10` repeated: many short runs and duplicates | FR-2 |
| `EverySmallSizeRandomized` | Every size from 0 to 64, five seeds each. Catches off-by-one errors at size boundaries | FR-2, FR-3 |
| `LargeRandomArray` | 3,000 values over the full `int` range, for all six algorithms | FR-2, FR-3 |
| `LargeInputsForFastAlgorithms` | 200,000 random, sorted, reversed and all-equal values, for merge, heap and quick sort only (quadratic sorts would be too slow). Covers quick sort's stack depth and its handling of equal keys | NFR-4 |

**Oracle.** `std::sort` is the reference, because it is not the code under test.
`KnownExample` checks one answer by hand, so the comparison itself is also checked.
