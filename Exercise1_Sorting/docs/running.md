# Running the Program: Exercise 1, Sorting Algorithms

> **Purpose.** How to build and run this exercise's code *outside* the unit tests, through the `sort_demo` command-line program. This file is also the specification the agent used to generate `src/main.cpp`.

## 1. Build

From this folder (needs a C++17 compiler and GNU Make):

```
make demo        # or just: make
```

This produces `bin/sort_demo`.

## 2. Usage

```
sort_demo                           sort a sample array with every algorithm
sort_demo <algorithm> <n1> <n2> ... sort the given integers
sort_demo --help

Algorithms: bubble, insertion, selection, merge, heap, quick, all
```

Through make: `make run ARGS="quick 5 -2 9 0"`.

## 3. Behaviour

| Situation | Result | Exit code |
|---|---|---|
| Valid input | Results printed to standard output | 0 |
| A value that is not a decimal integer in the `int` range | Error message on standard error | 1 |
| Unknown algorithm name | Error message and usage on standard error | 1 |
| `--help` or `-h` | Usage on standard output | 0 |

## 4. Sample output (captured from the real program)

```
$ ./bin/sort_demo
Input          [38, 27, 43, 3, 9, 82, 10, -5, 27, 0]
BubbleSort     [-5, 0, 3, 9, 10, 27, 27, 38, 43, 82]
InsertionSort  [-5, 0, 3, 9, 10, 27, 27, 38, 43, 82]
SelectionSort  [-5, 0, 3, 9, 10, 27, 27, 38, 43, 82]
MergeSort      [-5, 0, 3, 9, 10, 27, 27, 38, 43, 82]
HeapSort       [-5, 0, 3, 9, 10, 27, 27, 38, 43, 82]
QuickSort      [-5, 0, 3, 9, 10, 27, 27, 38, 43, 82]
```

```
$ ./bin/sort_demo quick 5 -2 9 0 -2
Input          [5, -2, 9, 0, -2]
QuickSort      [-2, -2, 0, 5, 9]
```

