# Quiz 1: Data Structures and Algorithms

MTH 9815, Software Engineering for Finance. C++17, built with GNU Make. Developed with
Claude Code: see [AI_TOOLING.md](AI_TOOLING.md).

| Exercise | Folder | Content |
|---|---|---|
| 1 | [Exercise1_Sorting](Exercise1_Sorting/) | Bubble, insertion, selection, merge, heap and quick sort |
| 2 | [Exercise2_MaxHeap_Add](Exercise2_MaxHeap_Add/) | Node-based max-heap (left and right children) with `Add()` |
| 3 | [Exercise3_MaxHeap_Remove](Exercise3_MaxHeap_Remove/) | The same heap extended with `RemoveMax()` and `Remove(value)` |
| 4 (bonus) | [Exercise4_Bonus_Sorting](Exercise4_Bonus_Sorting/) | Tim sort, shell sort and bucket sort, plus [complexity analysis](Exercise4_Bonus_Sorting/docs/complexity.md) |

## Documentation for each exercise (in `docs/`)

| File | Contents |
|---|---|
| `requirements.md` | Requirements for the exercise, design decisions, acceptance criteria |
| `coding_standards.md` | How to generate effective C++ code |
| `coding_style.md` | How to generate acceptable C++ code |
| `makefile_guide.md` | How to generate the Makefile that compiles the code into executables |
| `testing_guide.md` | How to generate the test cases that validate and verify the code, and the test plan |
| `running.md` | How to run the code outside the test cases, with real sample output |

The code is in `include/`, `src/` and `tests/`. [CLAUDE.md](CLAUDE.md) holds the
instructions the AI agent follows in this repository.

## Quick start

```
make            # build all four exercises
make test       # run every unit test
make sanitize   # run the tests under AddressSanitizer + UndefinedBehaviorSanitizer
make clean
```

Each exercise can also be built on its own: `cd Exercise1_Sorting && make test && ./bin/sort_demo`.
