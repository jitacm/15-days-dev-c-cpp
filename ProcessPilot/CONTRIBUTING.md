# Contributing to ProcessPilot

Welcome to **ProcessPilot**! Thank you for your interest in contributing to this open-source CPU scheduling and execution timeline simulator.

## Table of Contents

- [Development Environment Setup](#development-environment-setup)
- [Prerequisites](#prerequisites)
- [Forking and Cloning](#forking-and-cloning)
- [Creating a Feature Branch](#creating-a-feature-branch)
- [Project Structure](#project-structure)
- [C++17 Coding Standards](#c17-coding-standards)
- [Documentation and Testing](#documentation-and-testing)
- [Compilation and Verification](#compilation-and-verification)
- [Commit and Pull Request Workflow](#commit-and-pull-request-workflow)
- [Code Review Etiquette](#code-review-etiquette)

## Development Environment Setup

Ensure you have a C++17 compatible compiler (`g++` or `clang++`) and Git installed.

## Prerequisites

- **G++** supporting `-std=c++17`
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
cd ProcessPilot
```

## Creating a Feature Branch

```bash
git checkout -b feature/descriptive-branch-name
```

## Project Structure

```text
ProcessPilot/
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

## C++17 Coding Standards

- Compile strictly with `-std=c++17 -Wall -Wextra -Wpedantic` and zero warnings.
- Never place `using namespace std;` in headers.
- Schedulers must operate on a working copy of the input `std::vector<Process>` without mutating the caller's dataset.
- Validate process invariants (`id > 0`, `arrivalTime >= 0`, `burstTime > 0`) and time quantum (`> 0`).

## Documentation and Testing

- Keep `README.md` and `tests/TEST_CASES.md` synchronized with any scheduler or format changes.
- Verify all automated tests pass before submitting a pull request.

## Compilation and Verification

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude src/main.cpp src/Process.cpp src/FCFS.cpp src/SJF.cpp src/SRTF.cpp src/PriorityScheduler.cpp src/RoundRobin.cpp src/Metrics.cpp src/GanttChart.cpp src/FileManager.cpp -o processpilot
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude tests/test_main.cpp src/Process.cpp src/FCFS.cpp src/SJF.cpp src/SRTF.cpp src/PriorityScheduler.cpp src/RoundRobin.cpp src/Metrics.cpp src/GanttChart.cpp src/FileManager.cpp -o processpilot_tests
./processpilot_tests
```

## Commit and Pull Request Workflow

```bash
git add .
git commit -m "Describe the implemented change"
git push origin feature/descriptive-branch-name
```

Pull Request Checklist:
- [ ] Compiles cleanly with `-std=c++17 -Wall -Wextra -Wpedantic`
- [ ] All tests in `processpilot_tests` pass
- [ ] Sample datasets load and export accurately
- [ ] Documentation matches implementation

## Code Review Etiquette

- Explain scheduling edge cases and tie-breaking logic clearly in PR descriptions.
- Keep commits focused and collaborate respectfully during review.
