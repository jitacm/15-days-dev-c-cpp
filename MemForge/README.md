<div align="center">

![MemForge Banner](assets/images/banner.png)

# MemForge

**Dynamic Memory Allocation Simulator & Fragmentation Laboratory**

![Language](https://img.shields.io/badge/Language-C-00599C?style=for-the-badge&logo=c&logoColor=white)
![Standard](https://img.shields.io/badge/Standard-C11-1E90FF?style=for-the-badge)
![Difficulty](https://img.shields.io/badge/Difficulty-Intermediate--Advanced-7C3AED?style=for-the-badge)
![Platform](https://img.shields.io/badge/Platform-Windows%20%7C%20Linux%20%7C%20macOS-0F172A?style=for-the-badge)

</div>

---

## Table of Contents

- [Project Overview](#project-overview)
- [Problem Statement](#problem-statement)
- [Project Objectives](#project-objectives)
- [Real-World Applications](#real-world-applications)
- [Learning Outcomes](#learning-outcomes)
- [Technology Stack](#technology-stack)
- [Core Programming Concepts](#core-programming-concepts)
- [System Architecture](#system-architecture)
- [Application Workflow](#application-workflow)
- [Data Structure Explanation](#data-structure-explanation)
- [Structure Relationship Diagram](#structure-relationship-diagram)
- [Project Folder Structure](#project-folder-structure)
- [File-by-File Explanation](#file-by-file-explanation)
- [Implemented Features](#implemented-features)
- [Algorithm Explanation](#algorithm-explanation)
- [Time and Space Complexity](#time-and-space-complexity)
- [Prerequisites](#prerequisites)
- [Installation and Setup](#installation-and-setup)
- [Compilation and Execution](#compilation-and-execution)
- [VS Code Setup](#vs-code-setup)
- [How to Use](#how-to-use)
- [Sample Input and Output](#sample-input-and-output)
- [Sample Data Documentation](#sample-data-documentation)
- [Memory Management](#memory-management)
- [Error Handling](#error-handling)
- [Testing Instructions](#testing-instructions)
- [Troubleshooting](#troubleshooting)
- [Frequently Asked Questions](#frequently-asked-questions)
- [Contributing](#contributing)
- [Learning Resources](#learning-resources)
- [Acknowledgements](#acknowledgements)

---

## Project Overview

**MemForge** is a console-based C11 operating systems simulator that models contiguous dynamic memory partitioning in a safe, purely simulated address space. Users can configure a simulated memory pool, allocate blocks to processes using **First Fit**, **Best Fit**, or **Worst Fit**, deallocate blocks with automatic neighbor coalescing, inspect proportional memory maps, compute fragmentation metrics, and run side-by-side strategy comparisons on scriptable datasets.

- **Intended Users:** Computer science students, operating systems learners, and systems programming enthusiasts.
- **Core Functionality:** Linked-list partition management, three classical placement algorithms, adjacent free-block coalescing, real-time utilization and fragmentation telemetry, and reproducible script execution.
- **Key Concepts Demonstrated:** Dynamic heap allocation (`malloc`/`free`), singly linked list manipulation, deterministic tie-breaking, integer overflow guards, and modular C11 software architecture.

![MemForge Memory Allocation Concept](assets/images/concept.png)

---

## Problem Statement

Operating systems and runtime memory allocators must dynamically assign contiguous memory regions to concurrent processes of varying sizes. As processes arrive and terminate over time, allocations and deallocations break a contiguous memory pool into alternating used partitions and free holes.

This phenomenon—known as **external fragmentation**—causes allocation requests to fail even when the *sum* of all free blocks exceeds the requested size, simply because no *single contiguous hole* is large enough. Studying how placement strategies influence hole sizes and fragmentation directly builds intuition for OS memory management. MemForge simulates these mechanics over virtual integer address ranges without touching real physical or OS process memory.

---

## Project Objectives

1. **Model Contiguous Memory Partitioning:** Represent a linear simulated address space `[0, total_memory - 1]` as an ordered linked list of variable-sized blocks.
2. **Implement Classical Placement Strategies:** Provide clean, deterministic implementations of First Fit, Best Fit, and Worst Fit.
3. **Prevent Fragmentation Accumulation on Free:** Automatically coalesce physically adjacent free blocks upon every deallocation.
4. **Quantify Memory Health:** Compute utilization, largest/smallest free block, partition counts, and the external fragmentation index.
5. **Enable Controlled Comparisons:** Execute identical allocation/deallocation scripts across all three strategies from isolated fresh states.

---

## Real-World Applications

Contiguous variable-size allocation principles apply across systems engineering:

- **Kernel & Embedded Allocators:** Early OS memory managers, DMA buffer pools, and bare-metal RTOS heap allocators.
- **Custom C/C++ Arena & Slab Subsystems:** Game engines, database buffer pools, and high-frequency network appliances managing preallocated arenas.
- **GPU & VRAM Suballocators:** Managing linear device-memory heaps for textures and vertex buffers.

> **Educational vs. Production Distinction:** MemForge is an educational simulation operating over logical KB units in a singly linked list (`O(n)` traversal). Production allocators (such as `dlmalloc`, `jemalloc`, or Linux buddy/slab allocators) use segregated free lists, red-black trees, bitmaps, thread-local caches, hardware page tables, and lock-free synchronization.

---

## Learning Outcomes

- Designing self-referential `struct` definitions and managing linked-list node splitting and merging without dangling pointers.
- Enforcing structural invariants (`mem_verify_integrity`) across every state mutation.
- Writing defensive C11 input handling with `fgets()`, `strtol()`, `strtoul()`, and `ERANGE` overflow checking.
- Separating core data-model and algorithm modules from terminal presentation.
- Authoring standalone unit tests in pure C without external test frameworks.

---

## Technology Stack

| Component | Specification |
| :--- | :--- |
| **Language** | C (ISO C11) |
| **Compiler** | GCC (`gcc -std=c11 -Wall -Wextra -Wpedantic`) |
| **Standard Libraries** | `stdio.h`, `stdlib.h`, `string.h`, `stdint.h`, `stdbool.h`, `ctype.h`, `errno.h`, `limits.h` |
| **Data Structures** | Singly linked list (`MemoryBlock`), statistics aggregate (`MemoryStats`) |
| **Sample Data Format** | Plain-text line-oriented simulation scripts (`.txt`) |
| **Build Automation** | Standard GCC CLI and optional `Makefile` |
| **Supported Platforms** | Windows (PowerShell / CMD), Linux, macOS |

---

## Core Programming Concepts

| Concept | Implementation Details | Location |
| :--- | :--- | :--- |
| **Linked-List Partitioning** | `MemoryBlock` nodes linked sequentially in ascending `start_addr` order | [`include/memory.h`](include/memory.h), [`src/memory.c`](src/memory.c) |
| **Block Splitting** | Oversized free nodes split via `malloc(sizeof(MemoryBlock))` only after validating no address overflow | [`src/allocation.c`](src/allocation.c) (`mem_allocate`) |
| **Free-Block Coalescing** | Adjacent `!is_allocated` nodes merged in a single pass with `free(victim)` | [`src/memory.c`](src/memory.c) (`mem_coalesce_free_blocks`) |
| **Invariant Verification** | `mem_verify_integrity()` validates contiguous addresses, non-zero sizes, no unmerged free neighbors, and exact total sum | [`src/memory.c`](src/memory.c) |
| **Safe Input Parsing** | `util_read_line()`, `util_parse_int()`, `util_parse_size()` reject trailing tokens, negative sizes, and overflow | [`src/utils.c`](src/utils.c) |
| **Statistical Telemetry** | `mem_compute_stats()` aggregates totals and safely handles `free_memory == 0` | [`src/statistics.c`](src/statistics.c) |

---

## System Architecture

```mermaid
flowchart TB
    User["User / Terminal I/O"] --> Main["CLI Controller (src/main.c)"]
    Main --> Utils["Input & Parsing Utilities (src/utils.c)"]
    Main --> Vis["Visualization & Tables (src/visualization.c)"]
    Main --> Alloc["Allocation Engine (src/allocation.c)"]
    Main --> Stats["Statistics Calculator (src/statistics.c)"]
    Main --> Compact["Compaction (src/compaction.c)"]
    Main --> Scripts["Sample Scripts (data/*.txt)"]
    Alloc --> Mem["Memory Pool Manager (src/memory.c)"]
    Stats --> Mem
    Compact --> Mem
    Compact --> Stats
    Vis --> Mem
    Vis --> Stats
```

- **Application Layer (`main.c`):** Coordinates the 10-option menu loop, script interpreter, and multi-strategy comparison runner.
- **User Interaction (`utils.c`, `visualization.c`):** Reads and validates user input safely and renders aligned tables and proportional maps.
- **Algorithm & Model Layer (`allocation.c`, `memory.c`, `statistics.c`, `compaction.c`):** Owns the linked list, executes First/Best/Worst Fit, coalesces free partitions, compacts the pool, and computes utilization/fragmentation metrics.
- **Storage Layer (`data/*.txt`):** Stores deterministic command scripts (`MEMORY`, `ALLOC`, `FREE`, `COMPACT`).

---

## Application Workflow

```mermaid
flowchart TD
    Start(["Launch MemForge"]) --> InitMgr["Construct MemoryManager"]
    InitMgr --> Menu["Display Menu & Pool Summary"]
    Menu --> Choice{"User Choice (1-10)"}
    Choice -->|1| InitMem["Initialize Simulated Memory"]
    Choice -->|2| AllocMem["Validate PID/Size & Run Fit Strategy"]
    Choice -->|3| FreeMem["Free PID & Coalesce Adjacent Free Blocks"]
    Choice -->|4| ShowTbl["Print Block Table"]
    Choice -->|5| ShowMap["Render 60-Column Proportional Map"]
    Choice -->|6| ShowStats["Compute & Print Statistics"]
    Choice -->|7| RunSim["Run Script or Side-by-Side Comparison"]
    Choice -->|8| ResetMem["Reset Pool to Single Free Block"]
    Choice -->|9| Confirm{"Confirm Exit?"}
    Choice -->|10| CompactMem["Slide Blocks Down & Report the Cost"]
    InitMem --> Menu
    AllocMem --> Menu
    FreeMem --> Menu
    ShowTbl --> Menu
    ShowMap --> Menu
    ShowStats --> Menu
    RunSim --> Menu
    ResetMem --> Menu
    CompactMem --> Menu
    Confirm -->|No| Menu
    Confirm -->|Yes| Cleanup["mem_destroy() & Exit"]
```

---

## Data Structure Explanation

### 1. `MemoryBlock` (Linked-List Node)

Each node represents one contiguous partition of the simulated address space:

- `block_id` (`uint32_t`): Monotonically assigned identifier when blocks are created or split.
- `start_addr` (`size_t`): Inclusive zero-based starting offset in KB.
- `size` (`size_t`): Partition size in KB (always strictly positive).
- `is_allocated` (`bool`): `true` when assigned to a process (`USED`), `false` when available (`FREE`).
- `process_id` (`int`): Positive active PID when allocated; `-1` when free.
- `process_name` (`char[64]`): Null-terminated process label.
- `next` (`struct MemoryBlock *`): Pointer to the immediately adjacent higher-address partition (`NULL` at tail).

### 2. `MemoryManager` (Pool Descriptor)

Holds `head`, `total_memory`, `next_block_id`, and `initialized`. Every modification preserves the invariant that walking `head -> next` spans `[0, total_memory)` with zero overlaps, zero gaps, and no two consecutive free nodes.

---

## Structure Relationship Diagram

```mermaid
classDiagram
    class MemoryManager {
        +MemoryBlock* head
        +size_t total_memory
        +uint32_t next_block_id
        +bool initialized
    }

    class MemoryBlock {
        +uint32_t block_id
        +size_t start_addr
        +size_t size
        +bool is_allocated
        +int process_id
        +char[64] process_name
        +MemoryBlock* next
    }

    class MemoryStats {
        +size_t total_memory
        +size_t allocated_memory
        +size_t free_memory
        +size_t largest_free_block
        +size_t smallest_free_block
        +size_t free_block_count
        +size_t allocated_block_count
        +size_t total_block_count
        +double utilization_percent
        +double external_fragmentation_percent
    }

    class CompactionResult {
        +size_t moved_block_count
        +size_t moved_memory
        +size_t free_blocks_before
        +size_t free_blocks_after
        +size_t largest_free_before
        +size_t largest_free_after
    }

    MemoryManager "1" o-- "1..*" MemoryBlock : manages linked list
    MemoryBlock "0..1" --> "0..1" MemoryBlock : next
    MemoryManager ..> MemoryStats : summarized by
    MemoryManager ..> CompactionResult : compaction reports
```

---

## Project Folder Structure

```text
MemForge/
├── assets/
│   └── images/
│       ├── banner.png
│       └── concept.png
├── data/
│   ├── basic.txt
│   ├── compaction.txt
│   ├── comparison.txt
│   └── fragmentation.txt
├── include/
│   ├── allocation.h
│   ├── compaction.h
│   ├── memory.h
│   ├── statistics.h
│   ├── utils.h
│   └── visualization.h
├── output/
│   └── .gitkeep
├── src/
│   ├── allocation.c
│   ├── compaction.c
│   ├── main.c
│   ├── memory.c
│   ├── statistics.c
│   ├── utils.c
│   └── visualization.c
├── tests/
│   ├── TEST_CASES.md
│   └── test_main.c
├── .gitignore
├── CONTRIBUTING.md
├── Makefile
└── README.md
```

---

## File-by-File Explanation

| File | Role | Key Symbols |
| :--- | :--- | :--- |
| [`include/memory.h`](include/memory.h) | Core types, status codes, pool lifecycle API | `MemoryBlock`, `MemoryManager`, `MemStatus` |
| [`src/memory.c`](src/memory.c) | Pool init, reset, destroy, coalescing, invariant checks | `mem_init`, `mem_coalesce_free_blocks`, `mem_verify_integrity` |
| [`include/allocation.h`](include/allocation.h) | Strategy enum and allocation/deallocation prototypes | `AllocationStrategy`, `mem_allocate`, `mem_deallocate` |
| [`src/allocation.c`](src/allocation.c) | First/Best/Worst Fit selection, block splitting, free logic | `find_candidate_block`, `mem_allocate`, `mem_deallocate` |
| [`include/statistics.h`](include/statistics.h) | Telemetry aggregate struct and prototype | `MemoryStats`, `mem_compute_stats` |
| [`src/statistics.c`](src/statistics.c) | Utilization and external fragmentation calculation | `mem_compute_stats` |
| [`include/compaction.h`](include/compaction.h) | Compaction result struct and prototypes | `CompactionResult`, `mem_compact` |
| [`src/compaction.c`](src/compaction.c) | Moves blocks together and checks whether compaction would help | `mem_compact`, `mem_compaction_would_fit` |
| [`include/visualization.h`](include/visualization.h) | Terminal UI rendering prototypes | `vis_print_blocks_table`, `vis_print_memory_map` |
| [`src/visualization.c`](src/visualization.c) | Banner, menu, tables, proportional bar, comparison rows | `vis_print_banner`, `vis_print_statistics` |
| [`include/utils.h`](include/utils.h) | Safe input and parsing helpers | `util_read_line`, `util_parse_int`, `util_parse_size` |
| [`src/utils.c`](src/utils.c) | Bounded `fgets` input, trimming, `strtol`/`strtoul` validation | `util_parse_int`, `util_parse_size`, `util_prompt_confirm` |
| [`src/main.c`](src/main.c) | Interactive menu loop and simulation script runner | `main`, `execute_simulation_script` |
| [`tests/test_main.c`](tests/test_main.c) | 15-case standalone automated test suite | `main` (test runner) |

---

## Implemented Features

- Custom simulated pool initialization (`1 KB` up to `1 GiB`) represented as a single contiguous free block.
- Validated process allocation rejecting duplicate active PIDs, empty names, zero/negative sizes, and oversized requests.
- Three deterministic placement algorithms: **First Fit**, **Best Fit**, and **Worst Fit**.
- Exact-size allocation without spurious zero-byte remainder nodes.
- Process deallocation by PID with double-free protection and immediate multi-neighbor free-block coalescing.
- Memory compaction that turns scattered holes into one free block and reports the blocks and KB moved.
- A hint when a request fails only because free memory is split up.
- Formatted block partition table and 60-column proportional ASCII layout map.
- Detailed statistics including external fragmentation percentage.
- Scripted simulation loader with single-strategy trace and three-way isolated comparison mode.

---

## Algorithm Explanation

### 1. First Fit (`ALLOC_FIRST_FIT`)
- **Purpose:** Minimize allocation search latency by taking the earliest valid hole.
- **Working Principle:** Traverse from `head`; select the first block where `!is_allocated && size >= request_size`.
- **Source:** [`src/allocation.c`](src/allocation.c)

```text
for block = head; block != NULL; block = block->next:
    if !block->is_allocated and block->size >= request_size:
        return block
return NULL
```

### 2. Best Fit (`ALLOC_BEST_FIT`)
- **Purpose:** Minimize leftover fragment size inside the chosen hole.
- **Working Principle:** Scan all free blocks with `size >= request_size` and retain the one with minimal `size`. Ties are broken deterministically in favor of the lowest `start_addr` (strict `<` comparison).

### 3. Worst Fit (`ALLOC_WORST_FIT`)
- **Purpose:** Leave the largest possible remainder hole after splitting so subsequent medium requests may still fit.
- **Working Principle:** Scan all free blocks with `size >= request_size` and retain the one with maximal `size`. Ties are broken deterministically in favor of the lowest `start_addr` (strict `>` comparison).

### 4. Memory Coalescing (`mem_coalesce_free_blocks`)
- **Purpose:** Prevent artificial fragmentation between adjacent free blocks after deallocation.
- **Working Principle:** Walk from `head`. Whenever `curr` and `curr->next` are both free, add `curr->next->size` into `curr->size`, relink `curr->next = victim->next`, and `free(victim)`. Do not advance `curr` until its new neighbor is either allocated or `NULL`, automatically handling 3-way merges (left + middle + right).

### 5. Memory Compaction (`mem_compact`)
- **Purpose:** Remove external fragmentation when free memory is split between processes, where coalescing cannot help.
- **Working Principle:** Walk the list once. Give each allocated block the next low address, free every hole except the first, and place that hole at the end with all the free memory. Order, PIDs, names, sizes and block IDs do not change.
- **Cost:** A real system has to copy every block that moves, so the result reports the blocks and KB moved. Blocks already in place cost nothing.
- **Source:** [`src/compaction.c`](src/compaction.c)

```text
next_addr = 0
for block in list:
    if block is allocated:
        block.start_addr = next_addr
        next_addr += block.size
    else:
        remove block from the list
append one free block at next_addr holding all free memory
```

With `data/compaction.txt`, `684 KB` is free but the largest hole is `264 KB`, so a `350 KB` request fails. Compaction moves 2 blocks (`340 KB`), and the same request then succeeds.

### Numerical Walkthrough (`data/comparison.txt`)

Initial holes after setup: `200 KB` (addr `100`), `150 KB` (addr `350`), `350 KB` (addr `550`). Incoming requests: `140 KB`, `190 KB`, `340 KB`.

1. **First Fit:**
   - `140 KB` -> goes into `200 KB` hole (`100..239`), leaving `60 KB`.
   - `190 KB` -> skips `60` and `150`, goes into `350 KB` hole (`550..739`), leaving `160 KB`.
   - `340 KB` -> **Fails** (largest free block is `160 KB`). Final utilization: `63.00%`.
2. **Best Fit:**
   - `140 KB` -> goes into `150 KB` hole (`350..489`), leaving `10 KB`.
   - `190 KB` -> goes into `200 KB` hole (`100..289`), leaving `10 KB`.
   - `340 KB` -> fits into `350 KB` hole (`550..889`), leaving `10 KB`. All 3 succeed! Final utilization: `97.00%`.
3. **Worst Fit:**
   - `140 KB` -> goes into `350 KB` hole (`550..689`), leaving `210 KB`.
   - `190 KB` -> goes into `210 KB` hole (`690..879`), leaving `20 KB`.
   - `340 KB` -> **Fails** (largest free block is `200 KB`). Final utilization: `63.00%`.

---

## Time and Space Complexity

Let $n$ denote the number of partitions (allocated + free blocks) currently in the linked list:

| Operation | Time Complexity | Space Complexity | Notes |
| :--- | :--- | :--- | :--- |
| **Memory Initialization** | $O(1)$ | $O(1)$ | Allocates 1 root block |
| **First Fit Allocation** | $O(n)$ worst case | $O(1)$ | Stops at first match; best case $O(1)$ |
| **Best Fit Allocation** | $O(n)$ | $O(1)$ | Always inspects entire list |
| **Worst Fit Allocation** | $O(n)$ | $O(1)$ | Always inspects entire list |
| **Deallocation + Coalescing** | $O(n)$ | $O(1)$ | Finds PID and merges adjacent free nodes in one pass |
| **Compaction** | $O(n)$ | $O(1)$ | Relinks existing nodes, so it cannot run out of host memory |
| **Statistics Computation** | $O(n)$ | $O(1)$ | Single linear traversal |

**Trade-off:** First Fit is fastest in practice because it terminates early, whereas Best Fit maximizes immediate packing density at the expense of creating tiny leftover fragments (`10 KB` slivers) unless coalesced later.

---

## Prerequisites

- **GCC** (version 6.3 or newer recommended) with C11 support.
- Check compiler availability:

```bash
gcc --version
```

- Compatible with Windows PowerShell, Windows Command Prompt, VS Code integrated terminal, Linux bash/zsh, and macOS Terminal.

---

## Installation and Setup

Clone the repository and enter the `MemForge` directory:

```bash
git clone https://github.com/jitacm/15-days-dev-c-cpp.git
cd 15-days-dev-c-cpp
cd MemForge
```

If you have already cloned the repository and are currently at the repository root:

```bash
cd MemForge
```

---

## Compilation and Execution

### Windows PowerShell

```powershell
gcc -std=c11 -Wall -Wextra -Wpedantic -Iinclude src/main.c src/memory.c src/allocation.c src/statistics.c src/compaction.c src/visualization.c src/utils.c -o memforge.exe
.\memforge.exe
```

### Windows Command Prompt (CMD)

```cmd
gcc -std=c11 -Wall -Wextra -Wpedantic -Iinclude src/main.c src/memory.c src/allocation.c src/statistics.c src/compaction.c src/visualization.c src/utils.c -o memforge.exe
memforge.exe
```

### Linux and macOS

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic -Iinclude src/main.c src/memory.c src/allocation.c src/statistics.c src/compaction.c src/visualization.c src/utils.c -o memforge
./memforge
```

### Using Makefile (Optional)

```bash
make
make run
make test
make clean
```

*(On MinGW for Windows, use `mingw32-make` if `make` is aliased as `mingw32-make`.)*

---

## VS Code Setup

1. Open the `MemForge` folder in Visual Studio Code (`File -> Open Folder`).
2. Install the **C/C++** extension (`ms-vscode.cpptools`) if desired for IntelliSense.
3. Open the integrated terminal (`Ctrl + \``).
4. Verify `gcc --version` succeeds in the terminal.
5. Compile and run using the commands in [Compilation and Execution](#compilation-and-execution).
6. If you encounter `No such file or directory` for `#include "memory.h"`, confirm `-Iinclude` is present and your terminal working directory is `MemForge/`.

---

## How to Use

| Option | Action | Description |
| :--- | :--- | :--- |
| `1` | Initialize Memory | Sets total simulated memory in KB and creates Block #1 (`FREE`). |
| `2` | Allocate Process Memory | Prompts for unique PID, process name, size (KB), and placement strategy (`1-3`). |
| `3` | Deallocate Process Memory | Frees the block owned by a given PID and coalesces adjacent free blocks. |
| `4` | Display Memory Blocks | Prints the structured table of start/end addresses, sizes, PIDs, and status. |
| `5` | Visualize Memory Layout | Renders a 60-character proportional bar `[###...]` and segment breakdown. |
| `6` | View Memory Statistics | Displays utilization, free/used totals, block counts, and external fragmentation. |
| `7` | Run Sample Simulation | Runs `basic.txt`, `fragmentation.txt`, `comparison.txt`, a custom script, or `compaction.txt` in single or comparison mode. |
| `8` | Reset Simulation | Restores the active pool to a single free block of the current total size. |
| `9` | Exit | Prompts for confirmation, releases all linked-list nodes, and exits cleanly. |
| `10` | Compact Memory | Moves allocated blocks together and leaves one free block, then prints the cost and the new layout. |

---

## Sample Input and Output

Verified output from running `data/comparison.txt` (Mode 2) and `data/fragmentation.txt` (First Fit + Statistics):

```text
  Comparing strategies on 'data/comparison.txt' (isolated runs)...

+-------------+------+------+----------+----------+----------+----------+---------+
| Strategy    | Pass | Fail | Used(KB) | Free(KB) | MaxFree  | Util(%)  | Frag(%) |
+-------------+------+------+----------+----------+----------+----------+---------+
| First Fit   |   13 |    1 |      630 |      370 |      160 |   63.00% |  56.76% |
| Best Fit    |   14 |    0 |      970 |       30 |       10 |   97.00% |  66.67% |
| Worst Fit   |   13 |    1 |      630 |      370 |      200 |   63.00% |  45.95% |
+-------------+------+------+----------+----------+----------+----------+---------+
```

Resulting memory table, layout map, and statistics after running `data/fragmentation.txt` with First Fit:

```text
+-------+----------+----------+-----------+--------+--------------+--------+
|                           MEMORY BLOCK TABLE                               |
+-------+----------+----------+-----------+--------+--------------+--------+
| BlkID | Start    | End      | Size      | PID    | Process      | Status |
+-------+----------+----------+-----------+--------+--------------+--------+
| 1     | 0        | 119      | 120 KB    | 207    | SmallWorker  | USED   |
| 6     | 120      | 199      | 80 KB     | --     | --           | FREE   |
| 2     | 200      | 379      | 180 KB    | 202    | CacheNode    | USED   |
| 3     | 380      | 599      | 220 KB    | --     | --           | FREE   |
| 4     | 600      | 759      | 160 KB    | 204    | Indexer      | USED   |
| 5     | 760      | 1023     | 264 KB    | --     | --           | FREE   |
+-------+----------+----------+-----------+--------+--------------+--------+

  [#######.....##########.............##########...............]
  0                                                        1024 KB

+--------------------------------------+-------------------------------+
| Total Simulated Memory               |                      1024 KB  |
| Allocated Memory                     |                       460 KB  |
| Available (Free) Memory              |                       564 KB  |
| Largest Free Block                   |                       264 KB  |
| Smallest Free Block                  |                        80 KB  |
| Allocated Block Count                |                            3  |
| Free Block Count                     |                            3  |
| Total Partition Count                |                            6  |
| Memory Utilization                   |                      44.92 %  |
| External Fragmentation               |                      53.19 %  |
+--------------------------------------+-------------------------------+
```

---

## Sample Data Documentation

All sample files use a plain-text line-oriented directive syntax (`#` begins comments):

| File | Directives | Purpose |
| :--- | :--- | :--- |
| [`data/basic.txt`](data/basic.txt) | `MEMORY`, `ALLOC`, `FREE` | Shows basic allocation, adjacent deallocation (`102` + `103`), coalescing, and reuse (`320 KB`). |
| [`data/fragmentation.txt`](data/fragmentation.txt) | `MEMORY`, `ALLOC`, `FREE` | Demonstrates a `350 KB` allocation failing despite `684 KB` total free memory because the largest hole is `264 KB`. |
| [`data/compaction.txt`](data/compaction.txt) | `MEMORY`, `ALLOC`, `FREE`, `COMPACT` | Repeats the `350 KB` failure, compacts the pool, and shows the same request succeed. |
| [`data/comparison.txt`](data/comparison.txt) | `MEMORY`, `ALLOC`, `FREE` | Contrasts First Fit, Best Fit, and Worst Fit across `200`, `150`, and `350 KB` holes. |

Directive syntax:
- `COMPACT` (no arguments)
- `MEMORY <total_kb>` (positive integer)
- `ALLOC <pid> <name_no_spaces> <size_kb>`
- `FREE <pid>`

---

## Memory Management

- Every `MemoryBlock` is dynamically allocated with `malloc(sizeof(MemoryBlock))` and verified against `NULL`.
- `mem_init()` calls `mem_destroy()` before creating a fresh root node, preventing leaks when reinitializing.
- `mem_allocate()` checks `target->start_addr > SIZE_MAX - request_size` before computing the remainder block's `start_addr` and leaves the target untouched if `malloc()` fails.
- `mem_coalesce_free_blocks()` immediately `free()`s merged successor nodes.
- Exiting the program always invokes `mem_destroy(&mgr)`.

---

## Error Handling

- **Unitialized Pool:** Operations 2–6, 8 and 10 safely reject requests with a clear message before dereferencing `head`.
- **Invalid Numeric Input:** `util_parse_int()` and `util_parse_size()` reject letters, trailing characters, negative values for sizes, and out-of-range integers (`ERANGE`).
- **Duplicate PID & Double Free:** `mem_process_exists()` blocks duplicate active PIDs; `mem_deallocate()` returns `MEM_ERR_PROCESS_NOT_FOUND` on already freed or nonexistent PIDs.
- **Missing Script Files:** Displays a clear error without modifying the active pool.
- **EOF (`Ctrl+Z` / `Ctrl+D`):** Detected cleanly via `feof(stdin)` to terminate the loop and free all heap memory.

---

## Testing Instructions

Compile and run the automated test suite:

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic -Iinclude tests/test_main.c src/memory.c src/allocation.c src/statistics.c src/compaction.c -o memforge_tests
./memforge_tests
```

*(On Windows PowerShell: `.\memforge_tests.exe`)*

| Test ID | Test Scenario | Input | Expected Output | Verification Method |
| :--- | :--- | :--- | :--- | :--- |
| MF-01 | Memory initialization | `0`, then `1024` | `0` rejected; `1024` creates 1 free block `[0..1023]` | `test_memory_initialization` |
| MF-02 | First Fit allocation | Free `300@200`, `300@700`; alloc `150` | Allocated at `200..349` | `test_first_fit_allocation` |
| MF-03 | Best Fit allocation | Free `350@150`, `400@600`; alloc `220` | Allocated at `150..369` | `test_best_fit_allocation` |
| MF-04 | Worst Fit allocation | Free `200@100`, `600@400`; alloc `150` | Allocated at `400..549` | `test_worst_fit_allocation` |
| MF-05 | Exact-size allocation | `512` free; alloc `512` | Single `USED` node, `next == NULL` | `test_exact_size_allocation` |
| MF-06 | Insufficient contiguous memory | `200 + 200` free; alloc `300` | `MEM_ERR_NO_SUITABLE_BLOCK` | `test_insufficient_contiguous_memory` |
| MF-07 | Duplicate process rejection | Alloc PID `42` twice | `MEM_ERR_DUPLICATE_PROCESS` | `test_duplicate_process_rejection` |
| MF-08 | Deallocation & double-free | Free PID `7` twice | First `MEM_OK`, second `MEM_ERR_PROCESS_NOT_FOUND` | `test_successful_deallocation_and_double_free_prevention` |
| MF-09 | Adjacent block merging | Free P1, P3, then P2 | 2 merges -> single `900 KB` block | `test_adjacent_block_merging` |
| MF-10 | Statistics validation | `400` used / `600` free, then `1000` used | `Frag=33.33%`, then `0.00%` | `test_memory_statistics_validation` |
| MF-13 | Compaction | Holes of `100`, `150`, `300`; request `500` before and after | Fails, then succeeds; 2 blocks and `450 KB` moved | `test_compaction_gathers_free_memory` |
| MF-14 | Compaction with nothing to move | Empty, already compact and full pools | `MEM_OK`, 0 blocks moved, layout unchanged | `test_compaction_without_moves` |
| MF-15 | Compaction errors | `NULL` manager; uninitialised pool | `MEM_ERR_INVALID_ARG`; `MEM_ERR_NOT_INITIALIZED` | `test_compaction_error_states` |
| MF-16 | Compaction hint limits | `550` free, largest hole `300`; sizes `0`, `300`, `301`, `550`, `551` | Hint only for `301` and `550` | `test_compaction_hint_boundaries` |
| MF-17 | Random sequences | 20,000 allocate, free and compact steps | Integrity holds and memory is conserved at every step | `test_compaction_random_sequences` |

---

## Troubleshooting

- **`gcc` is not recognized:** Install MinGW-w64 / GCC (Windows), `build-essential` (Ubuntu/Debian), or Xcode Command Line Tools (macOS) and add it to `PATH`.
- **Missing header files (`memory.h: No such file or directory`):** Ensure `-Iinclude` is included in the compilation command and run from `MemForge/`.
- **Sample files fail to open:** Run the executable from the `MemForge/` directory so relative paths `data/basic.txt` resolve properly.
- **Wrong executable syntax:** Use `.\memforge.exe` in PowerShell, `memforge.exe` in CMD, and `./memforge` on Linux/macOS.

---

## Frequently Asked Questions

**Q: Does MemForge modify actual system RAM or OS processes?**  
No. All addresses (`0` to `total_memory - 1`) and process IDs exist purely inside the simulated `MemoryManager` linked list.

**Q: Why is external fragmentation 0% when 100% of memory is allocated?**  
When `free_memory == 0`, there are no fragmented free holes remaining; MemForge handles the zero denominator explicitly and reports `0.00%`.

**Q: How are ties broken in Best Fit and Worst Fit?**  
Both algorithms scan from lower addresses to higher addresses using strict `<` (Best Fit) or `>` (Worst Fit) comparisons, guaranteeing that ties always select the lowest-address matching block.

---

## Contributing

Please read [CONTRIBUTING.md](CONTRIBUTING.md) before submitting a pull request.

---

## Learning Resources

- [cppreference C Reference](https://en.cppreference.com/w/c)
- [GCC Online Documentation](https://gcc.gnu.org/onlinedocs/)
- [Operating System Concepts — Contiguous Memory Allocation](https://www.os-book.com/)

---

## Acknowledgements

- **JIT ACM Student Chapter**
- **15 Days Dev Challenge 2026**
- **C/C++ Development Domain**
