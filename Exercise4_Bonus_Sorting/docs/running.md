# Running the Program: Exercise 4, Tim, Shell and Bucket Sort

> **Purpose.** How to build and run this exercise's code *outside* the unit tests, through the `bonus_sort_demo` command-line program. This file is also the specification the agent used to generate `src/main.cpp`.

## 1. Build

From this folder (needs a C++17 compiler and GNU Make):

```
make demo        # or just: make
```

This produces `bin/bonus_sort_demo`.

## 2. Usage

```
bonus_sort_demo                           sort a sample array with every algorithm
bonus_sort_demo <algorithm> <n1> <n2> ... sort the given integers
bonus_sort_demo --help

Algorithms: tim, shell, bucket, all
```

Through make: `make run ARGS="tim 5 -2 9 0"`.

## 3. Behaviour

| Situation | Result | Exit code |
|---|---|---|
| Valid input | Results printed to standard output | 0 |
| A value that is not a decimal integer in the `int` range | Error message on standard error | 1 |
| Unknown algorithm name | Error message and usage on standard error | 1 |
| `--help` or `-h` | Usage on standard output | 0 |

## 4. Sample output (captured from the real program)

```
$ ./bin/bonus_sort_demo
Input          [38, 27, 43, 3, 9, 82, 10, -5, 27, 0]
TimSort        [-5, 0, 3, 9, 10, 27, 27, 38, 43, 82]
ShellSort      [-5, 0, 3, 9, 10, 27, 27, 38, 43, 82]
BucketSort     [-5, 0, 3, 9, 10, 27, 27, 38, 43, 82]
```

```
$ ./bin/bonus_sort_demo bucket 2147483647 -2147483648 0 42
Input          [2147483647, -2147483648, 0, 42]
BucketSort     [-2147483648, 0, 42, 2147483647]
```

