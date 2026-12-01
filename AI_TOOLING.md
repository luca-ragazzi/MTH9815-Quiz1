# Agentic AI Tooling Used

## Tool

| | |
|---|---|
| Agent | **Claude Code** (Anthropic), an agentic coding tool that reads and writes files and runs shell commands in the project folder |
| Interface | The Claude Code extension for Visual Studio Code, on macOS (Apple Silicon) |
| Model | Claude Opus 5.5 (`claude-opus-5-5`) |
| Toolchain the agent drove | Apple Clang 15 (C++17), GNU Make 3.81, AddressSanitizer and UBSan, git, GitHub CLI (`gh`) |

## How it was used: spec-driven development

1. **Understanding the assignment.** The agent read the assignment handout (`.docx`),
   summarised it, and raised the ambiguous points for the student to decide:
   - Does "with a left and right child" mean a tree of linked nodes or an array heap?
     Decision: linked nodes.
   - Does "remove an element" mean the maximum or any value? Decision: both.
   - Should each exercise get its own documents, and which test framework should be used?
     Decision: one full document set per exercise, and a small dependency-free test
     harness.
2. **Writing the specifications first.** For each exercise, the agent wrote the markdown
   files in `docs/` before any code: requirements, coding standards, coding style,
   Makefile guide, testing guide and running guide. `CLAUDE.md` at the root tells any
   future Claude Code session to read those files before touching the code.
3. **Generating code from the specs.** Headers, implementation, demo programs, unit tests
   and Makefiles were generated to match the documents. Exercise 2 was derived from
   Exercise 3's class with the removal code taken out, so the two heaps share the same
   `Add()`.
4. **Verification by the agent.** It built every exercise with
   `-Wall -Wextra -Wpedantic -Wshadow -Wconversion` (zero warnings) and ran all unit tests
   (72 in total). It also ran them under AddressSanitizer and UndefinedBehaviorSanitizer.
   The sample output in each `running.md` was captured from the real programs, not typed
   by hand.
5. **Submission.** The agent committed to git and pushed to GitHub with the GitHub CLI.
   At the student's request, the repository was then made public.
6. **Independent review.** After the first push, two checks were run against the
   assignment: a separate Claude Code review agent, and a build-and-test of a fresh clone
   downloaded from GitHub. Neither found a bug in the code. They did find documentation
   that did not match the code: test names in the Exercise 2 testing guide, sample output
   copied between exercises, and leftover mentions of a dropped benchmark mode. These were
   fixed in a follow-up commit.

## Reproducing the workflow

Open the repository in Claude Code. `CLAUDE.md` loads automatically. Example prompts:

- *"Read Exercise1_Sorting/docs and generate the code, Makefile and tests that satisfy
  them."*
- *"Add a test for X to Exercise 3, following docs/testing_guide.md."*
- *"Run make test and make sanitize at the root and fix anything that fails."*

## Notes

- Every design decision is recorded in each exercise's `requirements.md`, section 2.
- The test harness (`tests/mini_test.h`) was written for this project, so the code needs
  nothing beyond a C++17 compiler.
