# CLAUDE.md: instructions for the coding agent

This repository is the submission for **Quiz 1: Data Structures and Algorithms** of
MTH 9815 Software Engineering for Finance. It was built with Claude Code (see
[AI_TOOLING.md](AI_TOOLING.md)). Claude Code loads this file automatically at the start
of every session. It tells the agent how to work in this repository.

## Repository map

| Folder | Exercise |
|---|---|
| `Exercise1_Sorting/` | Bubble, insertion, selection, merge, heap and quick sort |
| `Exercise2_MaxHeap_Add/` | Node-based max-heap (left/right children) with `Add()` |
| `Exercise3_MaxHeap_Remove/` | The Exercise 2 heap extended with `RemoveMax()` and `Remove(value)` |
| `Exercise4_Bonus_Sorting/` | Tim sort, shell sort, bucket sort, and their complexity |

Each exercise folder is self-contained:

```
docs/      the specification (read first)
include/   public headers
src/       implementation and the demo program (main.cpp)
tests/     unit tests and the mini_test harness
Makefile   build, test, run, sanitize
```

## Workflow the agent must follow (spec-driven)

1. **Read the spec first.** Before generating or changing code in an exercise, read every
   file in that exercise's `docs/` folder:
   - `requirements.md`: what to build (the contract and acceptance criteria)
   - `coding_standards.md`: how to write *effective* C++ (correctness, safety, performance)
   - `coding_style.md`: how the code must *look* (naming, formatting, comments)
   - `makefile_guide.md`: how to generate the Makefile
   - `testing_guide.md`: how to generate the tests
   - `running.md`: how the program is run outside the tests (CLI contract)
2. **Ask, don't guess.** If a request conflicts with the docs or the docs are ambiguous,
   stop and ask the student. Change the docs first, then the code.
3. **Generate** the code so it satisfies the docs.
4. **Verify** before reporting completion: `make test` and `make sanitize` must pass and the
   build must produce zero compiler warnings.
5. **Keep docs truthful.** If program output changes, refresh the sample output in
   `running.md` (and the measured timings in `complexity.md` for Exercise 4).

## Commands

Run from the repository root (all exercises) or inside one exercise folder:

```
make            # build demo + tests
make test       # build and run the unit tests
make sanitize   # run the tests under AddressSanitizer + UndefinedBehaviorSanitizer
make clean      # delete build/ and bin/
```

## Ground rules

- C++17 and the standard library only. No third-party dependencies.
- Never edit generated output (`build/`, `bin/`).
- Never weaken, skip or delete a test to make it pass. Fix the code, or ask.
- Commit or push only when the student asks.
