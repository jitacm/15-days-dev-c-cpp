# Contributing to PixelLab

Welcome to **PixelLab**! Thank you for your interest in contributing to this open-source C11 digital image processing utility.

## Table of Contents

- [Development Environment Setup](#development-environment-setup)
- [Prerequisites](#prerequisites)
- [Forking and Cloning](#forking-and-cloning)
- [Creating a Feature Branch](#creating-a-feature-branch)
- [Project Structure](#project-structure)
- [C11 Coding Standards](#c11-coding-standards)
- [Memory and Buffer Safety](#memory-and-buffer-safety)
- [Documentation and Testing](#documentation-and-testing)
- [Compilation and Verification](#compilation-and-verification)
- [Commit and Pull Request Workflow](#commit-and-pull-request-workflow)
- [Code Review Etiquette](#code-review-etiquette)

## Development Environment Setup

Ensure you have a C11-compatible compiler (`gcc` or `clang`) and Git configured locally.

## Prerequisites

- **GCC** supporting `-std=c11`
- **Git**
- **GNU Make** (optional)

Verify your compiler:

```bash
gcc --version
```

## Forking and Cloning

```bash
git clone https://github.com/YOUR_USERNAME/15-days-dev-c-cpp.git
cd 15-days-dev-c-cpp
cd PixelLab
```

## Creating a Feature Branch

```bash
git checkout -b feature/descriptive-branch-name
```

## Project Structure

```text
PixelLab/
├── assets/images/
├── data/
├── docs/
├── include/
├── output/
├── src/
├── tests/
├── CONTRIBUTING.md
├── Makefile
└── README.md
```

## C11 Coding Standards

- Compile strictly with `-std=c11 -Wall -Wextra -Wpedantic` with zero warnings.
- Never rely on compiler-specific `struct` packing extensions when reading or writing BMP headers; decode/encode little-endian bytes explicitly.
- Keep interactive CLI prompts in `src/main.c` and `src/utils.c` separate from pixel operations.

## Memory and Buffer Safety

- Check dimension multiplication against `SIZE_MAX` before allocating pixel buffers.
- Validate all `fread()` / `fwrite()` return values and release buffers cleanly on malformed files.

## Documentation and Testing

- Update `README.md` and `tests/TEST_CASES.md` when adding new filters or transforms.
- Ensure all automated tests pass before submitting a pull request.

## Compilation and Verification

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic -Iinclude src/main.c src/image.c src/bmp.c src/ppm.c src/filters.c src/transform.c src/utils.c -o pixellab
gcc -std=c11 -Wall -Wextra -Wpedantic -Iinclude tests/test_main.c src/image.c src/bmp.c src/ppm.c src/filters.c src/transform.c -o pixellab_tests
./pixellab_tests
```

## Commit and Pull Request Workflow

```bash
git add .
git commit -m "Describe the implemented change"
git push origin feature/descriptive-branch-name
```

Pull Request Checklist:
- [ ] Compiles cleanly with `-std=c11 -Wall -Wextra -Wpedantic`
- [ ] All tests in `pixellab_tests` pass
- [ ] Sample BMP and PPM images load and export without artifacts
- [ ] Documentation reflects implemented features

## Code Review Etiquette

- Explain image coordinate conventions and edge-handling logic clearly.
- Keep commits focused and collaborate respectfully.
