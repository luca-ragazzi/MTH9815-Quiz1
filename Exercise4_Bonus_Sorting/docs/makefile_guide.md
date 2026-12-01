# Makefile Guide: Exercise 4, Tim, Shell and Bucket Sort

> **Purpose.** These are the instructions for generating this exercise's `Makefile`, and
> for using it. The `Makefile` in this exercise's folder was generated from this file. To
> regenerate it, give the agent this prompt:
> *"Generate the Makefile for this exercise, following docs/makefile_guide.md exactly."*

## 1. Requirements for the generated Makefile

- **Portable GNU Make.** It must work with GNU Make 3.81, the version macOS ships, and with
  GNU Make 4.x on Linux. Avoid newer features such as `.ONESHELL`, `$(file ...)` and
  grouped targets (`&:`).
- **Compiler-agnostic.** Do not hard-code a compiler. Use make's built-in `$(CXX)`, which
  defaults to `g++` (on macOS that runs Apple Clang). Users can override it, for example
  with `make CXX=clang++`.
- **Flags:**

  | Variable | Value | How to override |
  |---|---|---|
  | `CXXSTD` | `-std=c++17` | fixed |
  | `WARNINGS` | `-Wall -Wextra -Wpedantic -Wshadow -Wconversion` | fixed |
  | `CXXFLAGS` | `-O2 -g` by default (`?=`) | `make CXXFLAGS="-O0 -g"` |
  | `CPPFLAGS` | `-Iinclude` (appended with `+=`) | add more with `make CPPFLAGS=...` |
  | `LDFLAGS` | empty by default (`?=`) | `make LDFLAGS=...` |

- **Out-of-source build.** Object and dependency files go to `build/`, executables to
  `bin/`. Nothing is ever written into `src/`, `include/` or `tests/`. Both directories are
  variables (`BUILD_DIR`, `BIN_DIR`), so the sanitizer build can use its own.
- **Automatic header dependencies.** Compile with `-MMD -MP` and `-include` the generated
  `.d` files, so editing a header rebuilds exactly the objects that include it.
- **One pattern rule** compiles every `.cpp` file: `$(BUILD_DIR)/%.o: %.cpp`. Every recipe
  that writes a file first creates its directory with `mkdir -p $(@D)`.
- Every target that is not a file is listed in `.PHONY`.
- Recipe lines start with a **TAB** character, not spaces.
- `all` is the first target, so a bare `make` builds everything.
- The file starts with a comment naming the exercise and this guide.

## 2. Sources and outputs for this exercise

| Role | Source files | Output |
|---|---|---|
| Library code | `src/bonus_sorting.cpp` | linked into both programs |
| Demo program | `src/main.cpp` | `bin/bonus_sort_demo` |
| Unit tests | `tests/test_bonus_sorting.cpp` | `bin/bonus_sort_tests` |

## 3. Targets

| Target | What it does |
|---|---|
| `all` (default) | Builds `bin/bonus_sort_demo` and `bin/bonus_sort_tests` |
| `demo` | Builds only the demo program |
| `tests` | Builds only the test program |
| `test` | Builds and runs the unit tests. Exits non-zero if any test fails |
| `run` | Builds and runs the demo. Pass arguments with `ARGS="..."` |
| `sanitize` | Rebuilds the tests in `build/sanitize/` and `bin/sanitize/` with `-fsanitize=address,undefined -fno-omit-frame-pointer -fno-sanitize-recover=all` (at `-O1 -g`) and runs them. It does this by calling `$(MAKE) test` recursively with `BUILD_DIR`, `BIN_DIR`, `CXXFLAGS` and `LDFLAGS` overridden |
| `clean` | Deletes `build/` and `bin/` |
| `help` | Lists the targets |

The sanitized build uses separate directories, so its objects never mix with the normal
build. `-fno-sanitize-recover=all` makes any undefined-behaviour report abort the run, so
`make sanitize` fails instead of only printing a warning.

## 4. Usage

```
make                          # build everything
make test                     # run the unit tests
make run                      # run the demo with no arguments
make run ARGS="tim 5 -2 9 0"
make sanitize                 # run the tests under ASan + UBSan
make clean                    # remove build/ and bin/
make CXX=clang++ test         # use another compiler
make CXXFLAGS="-O0 -g" demo   # debug build of the demo
```

The repository root also has a Makefile. It runs the same targets (`all`, `test`,
`sanitize`, `clean`) in every exercise folder.

## 5. Checklist for the agent after generating the Makefile

1. `make clean && make` prints no compiler warnings.
2. After `touch include/bonus_sorting.h`, `make` rebuilds the objects that include it, which shows that
   dependency tracking works.
3. `make` run a second time with nothing changed rebuilds nothing.
4. `make test` and `make sanitize` both pass.
