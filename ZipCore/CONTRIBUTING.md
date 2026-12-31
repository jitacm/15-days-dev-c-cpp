# Contributing to ZipCore

Welcome to **ZipCore**! Thank you for your interest in contributing to this open-source lossless Huffman compression and binary archiving utility.

## Table of Contents

- [Development Environment Setup](#development-environment-setup)
- [Prerequisites](#prerequisites)
- [Forking and Cloning](#forking-and-cloning)
- [Creating a Feature Branch](#creating-a-feature-branch)
- [Project Structure](#project-structure)
- [C++17 Coding Standards](#c17-coding-standards)
- [Memory and Resource Management](#memory-and-resource-management)
- [Documentation and Testing](#documentation-and-testing)
- [Compilation and Verification](#compilation-and-verification)
- [Commit and Pull Request Workflow](#commit-and-pull-request-workflow)
- [Code Review Etiquette](#code-review-etiquette)

## Development Environment Setup

Ensure you have a modern C++17 toolchain (`g++` or `clang++`) and a standard terminal environment.

## Prerequisites

- **G++** (or Clang++) supporting `-std=c++17`
- **Git**
- **GNU Make** (optional)

Verify your compiler:

```bash
g++ --version
```

## Forking and Cloning

```bash
git clone https://github.com/YOUR_USERNAME/15-days-dev-c-cpp.git
cd 15-days-dev-c-cpp
cd ZipCore
```

## Creating a Feature Branch

```bash
git checkout -b feature/descriptive-branch-name
```

## Project Structure

```text
ZipCore/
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

- Declare classes and POD structs in `include/*.hpp`.
- Keep console I/O isolated inside `src/main.cpp`.
- Place unit tests in `tests/test_main.cpp` and document cases in `tests/TEST_CASES.md`.

## C++17 Coding Standards

- Compile cleanly with `-std=c++17 -Wall -Wextra -Wpedantic`.
- Never place `using namespace std;` in header files.
- Prefer standard STL headers (`<vector>`, `<array>`, `<queue>`, `<memory>`, `<fstream>`) over non-standard `<bits/stdc++.h>`.
- Use `const` references for read-only parameters and `std::unique_ptr` for tree ownership.
- Validate all archive headers, lengths, and byte counts before processing streams.

## Memory and Resource Management

- Rely on RAII (`std::unique_ptr`, `std::ifstream`, `std::ofstream`, `std::vector`) instead of raw `new`/`delete`.
- Clean up incomplete output files when compression or decompression throws an error.

## Documentation and Testing

- Update `README.md` and `tests/TEST_CASES.md` whenever behavior or archive specs change.
- Run the full automated test suite before submitting a pull request.

## Compilation and Verification

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude src/main.cpp src/HuffmanTree.cpp src/Compressor.cpp src/Decompressor.cpp src/BitWriter.cpp src/BitReader.cpp src/FileUtils.cpp -o zipcore
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude tests/test_main.cpp src/HuffmanTree.cpp src/Compressor.cpp src/Decompressor.cpp src/BitWriter.cpp src/BitReader.cpp src/FileUtils.cpp -o zipcore_tests
./zipcore_tests
```

## Commit and Pull Request Workflow

```bash
git add .
git commit -m "Describe the implemented change"
git push origin feature/descriptive-branch-name
```

Pull Request Checklist:
- [ ] Compiles with `-std=c++17 -Wall -Wextra -Wpedantic` with zero warnings
- [ ] All automated tests in `zipcore_tests` pass
- [ ] Byte-for-byte round-trip verification succeeds on text and binary samples
- [ ] Documentation accurately describes implemented functionality

## Code Review Etiquette

- Provide clear context in pull request descriptions.
- Respond constructively to reviewer feedback and keep commits focused.
