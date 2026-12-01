# Running the Program: Exercise 3, Max-Heap with Removal

> **Purpose.** How to build and run this exercise's code *outside* the unit tests, through the `heap_demo` command-line program. This file is also the specification the agent used to generate `src/main.cpp`.

## 1. Build

From this folder (needs a C++17 compiler and GNU Make):

```
make demo        # or just: make
```

This produces `bin/heap_demo`.

## 2. Usage

```
heap_demo                 add the sample values 5 3 17 10 84 19 6 22 9
heap_demo <n1> <n2> ...   add the given integers

After the adds it demonstrates RemoveMax(), Remove(value) of the last element,
and Remove(value) of a missing value.
```

Through make: `make run ARGS="5 3 17 10 84"`.

## 3. Behaviour

| Situation | Result | Exit code |
|---|---|---|
| Valid input | Results printed to standard output | 0 |
| A value that is not a decimal integer in the `int` range | Error message on standard error | 1 |

## 4. Sample output (captured from the real program)

```
$ ./bin/heap_demo
add 5 -> [5]
add 3 -> [5, 3]
add 17 -> [17, 3, 5]
add 10 -> [17, 10, 5, 3]
add 84 -> [84, 17, 5, 3, 10]
add 19 -> [84, 17, 19, 3, 10, 5]
add 6 -> [84, 17, 19, 3, 10, 5, 6]
add 22 -> [84, 22, 19, 17, 10, 5, 6, 3]
add 9 -> [84, 22, 19, 17, 10, 5, 6, 3, 9]

Tree (root on the left, right subtree above, left below):
        6
    19
        5
84
        10
    22
            9
        17
            3

RemoveMax() -> 84   heap: [22, 17, 19, 9, 10, 5, 6, 3]
Remove(3) -> true   heap: [22, 17, 19, 9, 10, 5, 6]
Remove(-12345) -> false   heap unchanged
size = 7, valid = yes
```

