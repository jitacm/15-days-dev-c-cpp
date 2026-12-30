# Contributing to MemForge

Welcome to **MemForge**! Thank you for your interest in contributing to this open-source operating systems and memory management simulator.

## Table of Contents

- [Development Environment Setup](#development-environment-setup)
- [Prerequisites](#prerequisites)
- [Forking and Cloning](#forking-and-cloning)
- [Creating a Feature Branch](#creating-a-feature-branch)
- [Project Structure](#project-structure)
- [C11 Coding Standards](#c11-coding-standards)
- [Memory Management Practices](#memory-management-practices)
- [Documentation and Testing](#documentation-and-testing)
- [Compilation and Verification](#compilation-and-verification)
- [Commit and Pull Request Workflow](#commit-and-pull-request-workflow)
- [Code Review Etiquette](#code-review-etiquette)

## Development Environment Setup

Ensure you have a clean C11 toolchain and a terminal capable of running `gcc` (and optionally `make`). Visual Studio Code, CLion, or any POSIX/Windows editor works well.

## Prerequisites

- **GCC** (or Clang) supporting C11 (`-std=c11`)
- **Git** for version control
- **GNU Make** (optional, direct `gcc` commands are always supported)

Verify your compiler:

```bash
gcc --version
```

## Forking and Cloning

1. Fork the repository on GitHub (`https://github.com/jitacm/15-days-dev-c-cpp`).
2. Clone your fork locally:

```bash
git clone https://github.com/YOUR_USERNAME/15-days-dev-c-cpp.git
cd 15-days-dev-c-cpp
cd MemForge
```

## Creating a Feature Branch

Always create a descriptive branch off the main branch before making edits:

```bash
git checkout -b feature/descriptive-branch-name
```

## Project Structure

```text
MemForge/
├── assets/images/
├── data/
├── include/
├── output/
├── src/
├── tests/
├── CONTRIBUTING.md
├── Makefile
└── README.md
```

- Place public declarations and data structures in `include/`.
- Keep algorithm logic decoupled from terminal input/output in `src/`.
- Add unit tests to `tests/test_main.c` and document scenarios in `tests/TEST_CASES.md`.

## C11 Coding Standards

- Compile strictly with `-std=c11 -Wall -Wextra -Wpedantic` with zero warnings.
- Use clear `PascalCase` for `typedef struct` / `enum` names and `snake_case` with module prefixes (`mem_`, `alloc_`, `vis_`, `util_`) for functions.
- Always add `#ifndef` / `#define` / `#endif` header guards in `.h` files.
- Use `const` on pointer parameters that are not modified.
- Avoid `gets()` and unbounded `scanf("%s", ...)`; use `fgets()` and validated numeric parsing (`strtol` / `strtoul`).
- Keep functions focused and concise with consistent 4-space indentation.

## Memory Management Practices

- Check every `malloc()` / `calloc()` return value against `NULL` before dereferencing.
- Ensure every allocated `MemoryBlock` node is freed cleanly via `mem_destroy()` or `mem_coalesce_free_blocks()`.
- Preserve address-space invariants: contiguous blocks starting at `0`, zero overlaps, and total size conservation across all operations.

## Documentation and Testing

- Update `README.md` if you alter CLI options, algorithms, or file formats.
- Update `tests/TEST_CASES.md` when adding new test cases.
- Ensure all existing and new tests in `tests/test_main.c` pass before opening a pull request.

## Compilation and Verification

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic -Iinclude src/main.c src/memory.c src/allocation.c src/statistics.c src/visualization.c src/utils.c -o memforge
gcc -std=c11 -Wall -Wextra -Wpedantic -Iinclude tests/test_main.c src/memory.c src/allocation.c src/statistics.c -o memforge_tests
./memforge_tests
```

## Commit and Pull Request Workflow

1. Stage only relevant MemForge files (`git status` to verify).
2. Write clear, imperative commit messages:

```bash
git add .
git commit -m "Describe the implemented change"
git push origin feature/descriptive-branch-name
```

3. Open a Pull Request targeting the upstream repository and verify the checklist below:
   - [ ] Compiles with `-std=c11 -Wall -Wextra -Wpedantic` without warnings
   - [ ] All automated tests pass (`memforge_tests`)
   - [ ] No memory leaks or dangling pointers introduced
   - [ ] Documentation and comments accurately reflect the code

## Code Review Etiquette

- Be open to constructive feedback and explain design trade-offs clearly.
- Keep discussions focused on correctness, clarity, and maintainability.
- Respect all contributors and maintainers in accordance with open-source community standards.
