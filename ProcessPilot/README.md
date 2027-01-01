<div align="center">

![ProcessPilot Banner](assets/images/banner.png)

# ProcessPilot

**CPU Scheduling & Process Execution Timeline Simulator**

![Language](https://img.shields.io/badge/Language-C%2B%2B-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![Standard](https://img.shields.io/badge/Standard-C%2B%2B17-10B981?style=for-the-badge)
![Difficulty](https://img.shields.io/badge/Difficulty-Intermediate-3B82F6?style=for-the-badge)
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
- [Class Diagram](#class-diagram)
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

**ProcessPilot** is an interactive C++17 operating systems CPU scheduling simulator that evaluates how single-core scheduling policies dispatch ready processes over logical discrete time. It implements **First Come First Serve (FCFS)**, **Non-Preemptive Shortest Job First (SJF)**, **Non-Preemptive Priority Scheduling**, **Round Robin (RR)**, and **Shortest Remaining Time First (SRTF)** (preemptive SJF), generates synchronized ASCII Gantt charts (with automatic tabular fallback for long timelines), computes per-process and aggregate metrics, and exports structured CSV reports.

- **Intended Users:** Operating systems students, instructors, and developers analyzing scheduling trade-offs between throughput, waiting time, and responsiveness.
- **Core Functionality:** Interactive process registration, CSV workload import, five discrete-time scheduling engines, explicit `IDLE` gap modeling, side-by-side comparison, and CSV report export.

![ProcessPilot Ready Queue and Execution Concept](assets/images/concept.png)

---

## Problem Statement

Modern computing environments routinely keep dozens of runnable processes competing for CPU time. Selecting which process executes next directly governs system responsiveness, average waiting time, turnaround latency, and CPU utilization:

- Running long jobs first causes a **convoy effect** that delays short interactive tasks.
- Always picking the shortest job minimizes average waiting time but risks **starvation** of long jobs.
- Fixed-quantum preemption improves response time at the cost of extra context switches.

ProcessPilot provides a deterministic logical-time testbed—without creating or terminating real OS processes—so users can compare all four classical policies against identical datasets.

---

## Project Objectives

1. **Pure Logical-Time Simulation:** Execute scheduling models deterministically without mutating the source process dataset.
2. **Comprehensive Metric Calculation:** Compute First Execution, Completion, Turnaround, Waiting, and Response times plus CPU utilization and throughput.
3. **Explicit Idle Modeling:** Represent CPU gaps before the first arrival or between separated bursts as `IDLE` intervals in Gantt charts and utilization formulas.
4. **Side-by-Side Comparison & Export:** Evaluate all four policies against one dataset and write clean CSV summaries to `output/`.

---

## Real-World Applications

- **OS Kernel Schedulers:** Linux CFS / EEVDF, Windows thread dispatchers, and BSD schedulers balance interactive responsiveness with batch throughput.
- **Real-Time & Embedded Systems:** Fixed-priority schedulers enforce deterministic response deadlines for avionics, robotics, and IoT controllers.
- **Compute Clusters & Job Queues:** Batch systems and cloud orchestrators schedule heterogeneous workloads with priority and fairness constraints.

> **Educational vs. Production Distinction:** ProcessPilot simulates a single logical CPU core with integer time units and zero context-switch overhead. Production OS schedulers manage multi-core affinity, preemption interrupts, priority aging, cache warmth, and I/O blocking queues.

---

## Learning Outcomes

- Designing polymorphic scheduler hierarchies (`Scheduler` base class and concrete subclasses) with `std::unique_ptr`.
- Managing FIFO ready queues (`std::queue`) and handling mid-quantum process arrivals accurately.
- Separating immutable workload inputs from simulation outputs (`ScheduleResult`).
- Parsing and exporting validated CSV files in C++17.

---

## Technology Stack

| Component | Specification |
| :--- | :--- |
| **Language** | C++ (ISO C++17) |
| **Compiler** | G++ (`g++ -std=c++17 -Wall -Wextra -Wpedantic`) |
| **Standard Libraries** | `<iostream>`, `<vector>`, `<queue>`, `<algorithm>`, `<memory>`, `<fstream>`, `<sstream>`, `<iomanip>`, `<stdexcept>` |
| **Data Formats** | CSV process workloads and exported summary reports |
| **Supported Platforms** | Windows (PowerShell / CMD), Linux, macOS |

---

## Core Programming Concepts

| Concept | Implementation | Source |
| :--- | :--- | :--- |
| **Polymorphic Dispatch** | Abstract `Scheduler` interface implemented by `FCFSScheduler`, `SJFScheduler`, `SRTFScheduler`, `PriorityScheduler`, `RoundRobinScheduler` | [`include/Scheduler.hpp`](include/Scheduler.hpp) |
| **Dataset Immutability** | Every `schedule(const std::vector<Process>&)` copies input into `working` before simulation | [`src/FCFS.cpp`](src/FCFS.cpp), [`src/RoundRobin.cpp`](src/RoundRobin.cpp) |
| **FIFO Ready Queue** | `std::queue<std::size_t>` tracks ready indices and enqueues new arrivals before re-queuing preempted tasks | [`src/RoundRobin.cpp`](src/RoundRobin.cpp) |
| **Metric Aggregation** | `MetricsCalculator::computeAggregate()` calculates averages, utilization, and throughput | [`src/Metrics.cpp`](src/Metrics.cpp) |
| **Adaptive Gantt Rendering** | Renders inline bar up to 14 slices and falls back to structured timeline table beyond that | [`src/GanttChart.cpp`](src/GanttChart.cpp) |

---

## System Architecture

```mermaid
flowchart TB
    CLI["Console Interface (src/main.cpp)"] --> FM["FileManager (src/FileManager.cpp)"]
    CLI --> Sched["Scheduler Hierarchy (include/Scheduler.hpp)"]
    CLI --> Gantt["GanttChart (src/GanttChart.cpp)"]
    Sched --> FCFS["FCFSScheduler"]
    Sched --> SJF["SJFScheduler"]
    Sched --> SRTF["SRTFScheduler"]
    Sched --> Prio["PriorityScheduler"]
    Sched --> RR["RoundRobinScheduler"]
    FCFS --> Metrics["MetricsCalculator (src/Metrics.cpp)"]
    SJF --> Metrics
    Prio --> Metrics
    RR --> Metrics
    FM --> CSV["CSV Datasets & Exports"]
```

---

## Application Workflow

```mermaid
flowchart TD
    Start(["Launch ProcessPilot"]) --> Menu["Display Menu (1-11)"]
    Menu --> Opt{"Choice"}
    Opt -->|1| Add["Validate & Add Process"]
    Opt -->|2| View["View Registered Processes"]
    Opt -->|3| Load["Load CSV Workload"]
    Opt -->|4| RunFCFS["Run FCFS"]
    Opt -->|5| RunSJF["Run SJF"]
    Opt -->|6| RunPrio["Run Priority"]
    Opt -->|7| RunRR["Prompt Quantum & Run Round Robin"]
    Opt -->|8| Comp["Run & Compare All 4 Algorithms"]
    Opt -->|9| Export["Export Result / Comparison CSV"]
    Opt -->|10| Clear["Clear Process List"]
    Opt -->|11| Exit{"Confirm Exit?"}
    Add --> Menu
    View --> Menu
    Load --> Menu
    RunFCFS --> Menu
    RunSJF --> Menu
    RunPrio --> Menu
    RunRR --> Menu
    Comp --> Menu
    Export --> Menu
    Clear --> Menu
    Exit -->|No| Menu
    Exit -->|Yes| Done(["Exit Cleanly"])
```

---

## Data Structure Explanation

- **`Process`:** Stores `id`, `name`, `arrivalTime`, `burstTime`, `priority`, and `remainingTime` with self-validation (`Process::validate()`).
- **`GanttSlice`:** Represents one contiguous execution or `IDLE` interval `[startTime, endTime)` with `processId`, `label`, and `isIdle`.
- **`std::queue<std::size_t>`:** Holds indices of arrived, unfinished processes in strict FIFO dispatch order for Round Robin.
- **`ScheduleResult`:** Bundles `algorithmName`, `processMetrics`, `gantt`, and `summary` (`AggregateMetrics`).

---

## Class Diagram

```mermaid
classDiagram
    class Scheduler {
        <<abstract>>
        +name() string
        +schedule(processes) ScheduleResult
    }
    class FCFSScheduler {
        +schedule(processes) ScheduleResult
    }
    class SJFScheduler {
        +schedule(processes) ScheduleResult
    }
    class PriorityScheduler {
        +schedule(processes) ScheduleResult
    }
    class RoundRobinScheduler {
        -int quantum_
        +schedule(processes) ScheduleResult
    }
    class Process {
        +int id
        +string name
        +int arrivalTime
        +int burstTime
        +int priority
        +int remainingTime
        +validate() void
    }
    class ScheduleResult {
        +string algorithmName
        +vector~ProcessMetrics~ processMetrics
        +vector~GanttSlice~ gantt
        +AggregateMetrics summary
    }
    class GanttChart {
        +render(slices, out) void
        +renderTimelineTable(slices, out) void
    }
    class FileManager {
        +loadProcessesFromCsv(path) vector~Process~
        +exportScheduleResultCsv(path, result) void
        +exportComparisonCsv(path, results) void
    }

    Scheduler <|-- FCFSScheduler
    Scheduler <|-- SJFScheduler
    Scheduler <|-- PriorityScheduler
    Scheduler <|-- RoundRobinScheduler
    Scheduler ..> Process : reads
    Scheduler ..> ScheduleResult : produces
    GanttChart ..> ScheduleResult : visualizes
    FileManager ..> Process : loads
    FileManager ..> ScheduleResult : exports
```

---

## Project Folder Structure

```text
ProcessPilot/
├── assets/
│   └── images/
│       ├── banner.png
│       └── concept.png
├── data/
│   ├── basic.csv
│   ├── mixed_arrivals.csv
│   ├── priority.csv
│   └── round_robin.csv
├── include/
│   ├── FileManager.hpp
│   ├── GanttChart.hpp
│   ├── Metrics.hpp
│   ├── Process.hpp
│   └── Scheduler.hpp
├── output/
│   └── .gitkeep
├── src/
│   ├── FCFS.cpp
│   ├── FileManager.cpp
│   ├── GanttChart.cpp
│   ├── Metrics.cpp
│   ├── PriorityScheduler.cpp
│   ├── Process.cpp
│   ├── RoundRobin.cpp
│   ├── SJF.cpp
│   ├── SRTF.cpp
│   └── main.cpp
├── tests/
│   ├── TEST_CASES.md
│   └── test_main.cpp
├── .gitignore
├── CONTRIBUTING.md
├── Makefile
└── README.md
```

---

## File-by-File Explanation

| File | Role | Key Symbols |
| :--- | :--- | :--- |
| [`include/Process.hpp`](include/Process.hpp) / [`src/Process.cpp`](src/Process.cpp) | Process data model & field validation | `Process`, `Process::validate` |
| [`include/Scheduler.hpp`](include/Scheduler.hpp) | Abstract scheduler base and 5 concrete classes | `Scheduler`, `FCFSScheduler`, `SJFScheduler`, `SRTFScheduler`, `PriorityScheduler`, `RoundRobinScheduler` |
| [`src/FCFS.cpp`](src/FCFS.cpp) | Arrival-ordered non-preemptive execution | `FCFSScheduler::schedule` |
| [`src/SJF.cpp`](src/SJF.cpp) | Shortest available burst selection | `SJFScheduler::schedule` |
| [`src/PriorityScheduler.cpp`](src/PriorityScheduler.cpp) | Lowest-priority-number-first non-preemptive scheduler | `PriorityScheduler::schedule` |
| [`src/RoundRobin.cpp`](src/RoundRobin.cpp) | Fixed-quantum FIFO ready queue scheduler | `RoundRobinScheduler::schedule` |
| [`include/Metrics.hpp`](include/Metrics.hpp) / [`src/Metrics.cpp`](src/Metrics.cpp) | Aggregate metric computation | `MetricsCalculator::computeAggregate` |
| [`include/GanttChart.hpp`](include/GanttChart.hpp) / [`src/GanttChart.cpp`](src/GanttChart.cpp) | ASCII Gantt chart and long-timeline table | `GanttChart::render`, `renderTimelineTable` |
| [`include/FileManager.hpp`](include/FileManager.hpp) / [`src/FileManager.cpp`](src/FileManager.cpp) | CSV dataset importer and summary exporter | `FileManager::loadProcessesFromCsv`, `exportComparisonCsv` |
| [`src/main.cpp`](src/main.cpp) | 11-option interactive CLI | `main` |
| [`tests/test_main.cpp`](tests/test_main.cpp) | 10-case automated verification suite | `main` (test runner) |

---

## Implemented Features

- Interactive process addition with duplicate PID, arrival (`>= 0`), and burst (`> 0`) validation.
- CSV workload loading with strict 5-column and duplicate checks.
- Five CPU scheduling algorithms: FCFS, SJF (non-preemptive), SRTF (preemptive), Priority (non-preemptive), and Round Robin.
- Exact per-process metrics (`FirstExec`, `Completion`, `Turnaround`, `Waiting`, `Response`) and aggregate metrics (`Avg Wait`, `Avg Turnaround`, `Avg Response`, `CPU Utilization`, `Throughput`).
- Formatted console Gantt chart with explicit `IDLE` blocks and tabular fallback for timelines exceeding 14 slices.
- Side-by-side 5-algorithm comparison and CSV export.

---

## Algorithm Explanation

### 1. First Come First Serve (`FCFS`)
Sorts processes stably by `(arrivalTime, id)`. Runs each process to completion; inserts an `IDLE` slice whenever `currentTime < proc.arrivalTime`.

### 2. Shortest Job First (`SJF`)
At each decision point `currentTime`, selects the unfinished arrived process (`arrivalTime <= currentTime`) with minimum `burstTime`. Ties break deterministically by earlier `arrivalTime`, then lower `id`.

### 3. Shortest Remaining Time First (`SRTFScheduler`)
Preemptive SJF: at each decision point, selects the arrived unfinished process with the smallest remaining burst time. A newly arrived process preempts the running process only when its remaining time is strictly shorter. Equal remaining times retain the current process; initial ties are resolved by arrival time and then PID. CPU idle intervals are explicitly recorded.

### 4. Priority Scheduling (`PriorityScheduler`)
Selects the arrived unfinished process with the **lowest numerical `priority`** (where `1` outranks `4`). Ties break deterministically by earlier `arrivalTime`, then lower `id`.

### 5. Round Robin (`RoundRobinScheduler`)
Maintains a FIFO `readyQueue` with time quantum $Q > 0$:
```text
enqueue all processes with arrivalTime <= currentTime in (arrivalTime, id) order
while completedCount < n:
    if readyQueue is empty:
        emit IDLE from currentTime to nextArrival
        currentTime = nextArrival
        enqueue arrivals <= currentTime
    idx = readyQueue.pop()
    slice = min(Q, proc[idx].remainingTime)
    execute proc[idx] for [currentTime, currentTime + slice]
    currentTime += slice
    enqueue any processes arriving in (prevTime, currentTime]
    if proc[idx].remainingTime > 0:
        readyQueue.push(idx)
```

### Manually Verified Numerical Example (`data/basic.csv`)

Processes: `P1(arr=0, burst=5)`, `P2(arr=1, burst=3)`, `P3(arr=2, burst=8)`, `P4(arr=3, burst=6)`.

- **FCFS Execution:** `P1 [0..5] -> P2 [5..8] -> P3 [8..16] -> P4 [16..22]`
  - `P1`: Turn = `5 - 0 = 5`, Wait = `5 - 5 = 0`, Resp = `0 - 0 = 0`
  - `P2`: Turn = `8 - 1 = 7`, Wait = `7 - 3 = 4`, Resp = `5 - 1 = 4`
  - `P3`: Turn = `16 - 2 = 14`, Wait = `14 - 8 = 6`, Resp = `8 - 2 = 6`
  - `P4`: Turn = `22 - 3 = 19`, Wait = `19 - 6 = 13`, Resp = `16 - 3 = 13`
  - **Averages:** Wait = `(0 + 4 + 6 + 13) / 4 = 5.75`, Turnaround = `(5 + 7 + 14 + 19) / 4 = 11.25`.
- **SJF Execution:** At `t=0` only `P1` is ready `[0..5]`. At `t=5`, `P2(3), P4(6), P3(8)` are ready -> `P2 [5..8] -> P4 [8..14] -> P3 [14..22]`.
  - **Averages:** Wait = `(0 + 4 + 12 + 5) / 4 = 5.25`, Turnaround = `(5 + 7 + 20 + 11) / 4 = 10.75`.

---

## Time and Space Complexity

Let $n$ be the number of processes and $S$ be the number of Round Robin execution slices ($\sum \lceil \text{burst}_i / Q \rceil$):

| Algorithm | Time Complexity | Space Complexity | Notes |
| :--- | :--- | :--- | :--- |
| **FCFS** | $O(n \log n)$ | $O(n)$ | Dominated by arrival sort |
| **SJF (Non-Preemptive)** | $O(n^2)$ | $O(n)$ | Linear ready scan per dispatch |
| **Priority (Non-Preemptive)** | $O(n^2)$ | $O(n)$ | Linear ready scan per dispatch |
| **SRTF (Preemptive)** | $O(n^2 + B)$ | $O(n)$ | $B$ is total simulated burst time |
| **Round Robin** | $O(n \log n + S)$ | $O(n + S)$ | $S$ depends inversely on quantum $Q$ |

---

## Prerequisites

- **G++** (GCC 6.3 or newer recommended) supporting `-std=c++17`.
- Verify compiler installation: `g++ --version`.

---

## Installation and Setup

```bash
git clone https://github.com/jitacm/15-days-dev-c-cpp.git
cd 15-days-dev-c-cpp
cd ProcessPilot
```

If already at the repository root:

```bash
cd ProcessPilot
```

---

## Compilation and Execution

### Windows PowerShell

```powershell
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude src/main.cpp src/Process.cpp src/FCFS.cpp src/SJF.cpp src/SRTF.cpp src/PriorityScheduler.cpp src/RoundRobin.cpp src/Metrics.cpp src/GanttChart.cpp src/FileManager.cpp -o processpilot.exe
.\processpilot.exe
```

### Windows Command Prompt (CMD)

```cmd
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude src/main.cpp src/Process.cpp src/FCFS.cpp src/SJF.cpp src/SRTF.cpp src/PriorityScheduler.cpp src/RoundRobin.cpp src/Metrics.cpp src/GanttChart.cpp src/FileManager.cpp -o processpilot.exe
processpilot.exe
```

### Linux and macOS

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude src/main.cpp src/Process.cpp src/FCFS.cpp src/SJF.cpp src/SRTF.cpp src/PriorityScheduler.cpp src/RoundRobin.cpp src/Metrics.cpp src/GanttChart.cpp src/FileManager.cpp -o processpilot
./processpilot
```

### Using Makefile (Optional)

```bash
make
make run
make test
make clean
```

---

## VS Code Setup

1. Open `ProcessPilot/` in Visual Studio Code.
2. Open the integrated terminal (`Ctrl + \``).
3. Run the `g++` compilation command from the `ProcessPilot/` directory so `-Iinclude` and `data/*.csv` paths resolve accurately.

---

## How to Use

- Options `1–3` manage the active process workload (add manually, inspect table, or load CSV).
- Options `4–8` execute FCFS, SJF, Priority, Round Robin, or SRTF (prompting for time quantum $Q > 0$ for Round Robin).
- Option `9` compares all five schedulers on the exact same process list without mutating it.
- Option `10` exports the last single-algorithm detail table or comparison table to a CSV file.
- Option `11` clears processes. Option `12` exits safely after confirmation.

---

## Sample Input and Output

Verified output running `data/basic.csv` with Round Robin (`Q=3`) and Compare All Algorithms:

```text
  Gantt Chart:
  +-----+-----+-----+-----+-----+-----+-----+-----+
  | P1  | P2  | P3  | P4  | P1  | P3  | P4  | P3  |
  +-----+-----+-----+-----+-----+-----+-----+-----+
  0     3     6     9    12    14    17    20    22

+---------------------------+----------+----------+----------+----------+------------+
| Algorithm                 | Avg Wait | Avg Turn | Avg Resp | CPU Util | Throughput |
+---------------------------+----------+----------+----------+----------+------------+
| FCFS                      |     5.75 |    11.25 |     5.75 |  100.00% |     0.1818 |
| SJF (Non-Preemptive)      |     5.25 |    10.75 |     5.25 |  100.00% |     0.1818 |
| Priority (Non-Preemptive) |     5.25 |    10.75 |     5.25 |  100.00% |     0.1818 |
| Round Robin (Q=3)         |     8.50 |    14.00 |     3.00 |  100.00% |     0.1818 |
+---------------------------+----------+----------+----------+----------+------------+
```

---

## Sample Data Documentation

CSV columns: `id` (positive int), `name` (string), `arrival_time` (non-negative int), `burst_time` (positive int), `priority` (int; lower = higher priority).

| Dataset | Purpose |
| :--- | :--- |
| [`data/basic.csv`](data/basic.csv) | Staggered arrivals `0..3` for clear baseline comparison |
| [`data/priority.csv`](data/priority.csv) | Simultaneous arrivals and tied priorities (`P3`, `P4`) |
| [`data/round_robin.csv`](data/round_robin.csv) | Mix of long (`10`) and short (`3`) bursts demonstrating time-slicing |
| [`data/mixed_arrivals.csv`](data/mixed_arrivals.csv) | Disjoint arrival clusters (`2`, `15`, `25`) forcing explicit CPU `IDLE` windows |

---

## Memory Management

All scheduler state lives in standard STL containers (`std::vector`, `std::queue`, `std::string`) and polymorphic instances use `std::unique_ptr<Scheduler>`, ensuring automatic RAII cleanup with zero manual `delete` calls.

---

## Error Handling

- Rejects duplicate PIDs, negative arrival times, zero/negative burst times, zero/negative Round Robin quantums, empty workloads, and malformed CSV lines.
- Handles `EOF` cleanly without infinite input loops.

---

## Testing Instructions

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude tests/test_main.cpp src/Process.cpp src/FCFS.cpp src/SJF.cpp src/SRTF.cpp src/PriorityScheduler.cpp src/RoundRobin.cpp src/Metrics.cpp src/GanttChart.cpp src/FileManager.cpp -o processpilot_tests
./processpilot_tests
```

*(On Windows PowerShell: `.\processpilot_tests.exe`)*

| Test ID | Scenario | Expected Output | Verification |
| :--- | :--- | :--- | :--- |
| PP-01 | FCFS | Avg Wait `5.75`, Avg Turn `11.25` | `test_fcfs_scheduling` |
| PP-02 | SJF | Avg Wait `5.25`, Avg Turn `10.75` | `test_sjf_scheduling` |
| PP-03 | Priority | Order `P2 -> P3 -> P4 -> P1` | `test_priority_scheduling` |
| PP-04 | Round Robin | 5 slices, `P3=8, P1=10, P2=11` | `test_round_robin_scheduling` |
| PP-05 | Simultaneous arrivals | Ordered by PID `1 -> 2 -> 3` | `test_simultaneous_arrivals` |
| PP-06 | CPU idle periods | `totalIdleTime = 7`, `50%` utilization | `test_cpu_idle_periods` |
| PP-07 | Invalid burst time | Throws `std::invalid_argument` | `test_invalid_burst_time` |
| PP-08 | Invalid quantum | Throws `std::invalid_argument` | `test_invalid_quantum` |
| PP-09 | Waiting time formula | Matches `turnaround - burst` | `test_waiting_time_calculation` |
| PP-10 | Turnaround & response | Matches `completion - arrival` & `firstExec - arrival` | `test_turnaround_and_response_time_calculation` |

---

## Troubleshooting

- **`g++` not recognized:** Install MinGW-w64 / GCC and verify `PATH`.
- **CSV fails to load:** Run from `ProcessPilot/` so `data/*.csv` paths resolve.

---

## Frequently Asked Questions

**Q: Does lower priority number mean higher or lower priority?**  
Lower numerical value indicates **higher priority** (e.g., priority `1` runs before priority `4`).

**Q: How does Round Robin handle a process that arrives at the exact moment a quantum expires?**  
Newly arrived processes (`arrivalTime <= currentTime`) are pushed into the FIFO ready queue *before* the preempted process is re-enqueued.

---

## Contributing

Please read [CONTRIBUTING.md](CONTRIBUTING.md) before submitting a pull request.

---

## Learning Resources

- [cppreference C++ Reference](https://en.cppreference.com/w/cpp)
- [Operating System Concepts — CPU Scheduling](https://www.os-book.com/)

---

## Acknowledgements

- **JIT ACM Student Chapter**
- **15 Days Dev Challenge 2026**
- **C/C++ Development Domain**
