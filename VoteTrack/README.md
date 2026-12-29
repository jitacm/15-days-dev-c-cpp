![VoteTrack banner](assets/banner.svg)

# VoteTrack — Election Management Simulator

<kbd>C</kbd> <kbd>C11</kbd> <kbd>gcc / Clang</kbd> <kbd>Windows · Linux · macOS</kbd>

## Table of Contents

- [Project Overview](#project-overview)
- [Problem Statement](#problem-statement)
- [Project Objectives](#project-objectives)
- [Real-World Applications](#real-world-applications)
- [Learning Outcomes](#learning-outcomes)
- [Technology Stack](#technology-stack)
- [Programming Concepts](#programming-concepts)
- [System Architecture](#system-architecture)
- [Application Workflow](#application-workflow)
- [Data Structures](#data-structures)
- [Project Folder Structure](#project-folder-structure)
- [File-by-File Explanation](#file-by-file-explanation)
- [Existing Features](#existing-features)
- [Installation Guide](#installation-guide)
- [Compilation Instructions](#compilation-instructions)
- [How to Use](#how-to-use)
- [Sample Input and Output](#sample-input-and-output)
- [Algorithms and Business Logic](#algorithms-and-business-logic)
- [Time and Space Complexity](#time-and-space-complexity)
- [Sample Data](#sample-data)
- [Error Handling](#error-handling)
- [Testing Instructions](#testing-instructions)
- [Contribution Opportunities](#contribution-opportunities)
- [Future Enhancements](#future-enhancements)
- [Known Limitations](#known-limitations)
- [Troubleshooting](#troubleshooting)
- [Frequently Asked Questions](#frequently-asked-questions)
- [Contributing](#contributing)
- [Learning Resources](#learning-resources)
- [Acknowledgements](#acknowledgements)

## Project Overview

VoteTrack models a fictional classroom contest. Register candidates and voters, simulate ballot submission and examine counts as participation changes. All identities and groups in the example are invented.

## Problem Statement

A simple tally must distinguish no votes from a tied lead and reject repeated submissions. VoteTrack stores participation separately from candidate totals. It is unsuitable for real elections or real personal data.

## Project Objectives

- Check IDs against separate rolls.
- Count confirmed ballots once per voter.
- Report every tied leader.

## Real-World Applications

Classroom mock polls, lessons about aggregate counts and discussions of the limits of session-only participation checks.

## Learning Outcomes

Trace two linear searches and a maximum scan. Explain why checking the maximum for zero matters before declaring a tie.

## Technology Stack

| Technology | Purpose | Use in VoteTrack |
|---|---|---|
| C11 | Program structure | election module and the menu |
| stdio and stdlib | Text input | fgets and strtol check complete responses |
| Structures and arrays | Data management | Check IDs against separate rolls |
| gcc and optional Make | Build | Compile the three translation units together |

## Programming Concepts

An index selects one candidate in a bounded array. Incrementing that counter after confirmation leaves every other candidate unchanged.

```c
poll->choices[c].votes++;
```

The number helper uses strtol and rejects trailing characters. Zero signals the end of input because all valid choices are positive.

## System Architecture

The menu owns an Election. addCandidate and addVoter populate separate arrays. cast checks both indices before updating a participation flag and a counter. results reads only candidates.

## Application Workflow

```mermaid
flowchart TD
    A["Voter ID"] --> B{"Eligible voter?"}
    B -->|No| X["Reject request"]
    B -->|Yes| C["Select candidate"]
    C --> D{"Valid candidate?"}
    D -->|No| X
    D -->|Yes| E["Review choice"]
    E --> F{"Confirmed?"}
    F -->|Yes| G["Count and mark"]
    F -->|No| H["Leave totals unchanged"]
    
```

## Data Structures

| Type and field | Data type | Role | Example |
|---|---|---|---|
| `Candidate.id` | `int` | `Candidate key` | `1` |
| `Candidate.name` | `char[31]` | `Display name` | `Ira Bell` |
| `Candidate.group` | `char[21]` | `Fictional group` | `Maple` |
| `Candidate.votes` | `int` | `Aggregate count` | `1` |
| `Voter.id` | `int` | `Roll key` | `11` |
| `Voter.name` | `char[31]` | `Fictional name` | `Lee Rai` |
| `Voter.voted` | `int` | `Participation flag` | `1` |
| `Election.choices` | `Candidate[30]` | `Candidate list` | `Maple entry` |
| `Election.voters` | `Voter[500]` | `Separate roll` | `Lee Rai` |
| `Election.size` | `int` | `Candidates used` | `2` |
| `Election.registered` | `int` | `Voters used` | `2` |

## Project Folder Structure

- **include/** — election.h, utils.h
- **src/** — main.c, election.c, utils.c
- **data/** — election.txt
- **assets/** — banner.svg
- **tests/** — TEST_CASES.md
- **Project root** — README.md, CONTRIBUTING.md, Makefile and .gitignore

## File-by-File Explanation

| File | Responsibility |
|---|---|
| [src/main.c](src/main.c) | Welcome screen, choice dispatch and session exit. |
| [src/election.c](src/election.c) | The menu owns an Election. addCandidate and addVoter populate separate arrays. cast checks both indices before updating a participation flag and a counter. results reads only candidates. |
| [include/election.h](include/election.h) | Types and public operations for election. |
| [include/utils.h](include/utils.h) | Declarations for shared input functions. |
| [src/utils.c](src/utils.c) | Line reading, numeric limits and yes/no confirmation. |
| [data/election.txt](data/election.txt) | Two pipe-separated sections list candidates and voters for manual entry. They contain no preferences. Restarting clears registrations, totals and participation flags. |
| [assets/banner.svg](assets/banner.svg) | Local vector artwork for this guide. |
| [tests/TEST_CASES.md](tests/TEST_CASES.md) | Reproducible terminal sessions and verification status. |
| [Makefile](Makefile) | Build target and header dependencies. |
| [.gitignore](.gitignore) | Local compiler and editor artifacts. |
| [README.md](README.md) | Build guide and worked example. |
| [CONTRIBUTING.md](CONTRIBUTING.md) | Proposals, review workflow and issue templates. |

## Existing Features

| Menu | Action | Behavior |
|---|---|---|
| 1 | Register Candidate | Enter candidate ID, name and group |
| 2 | View Candidates | List IDs and affiliations |
| 3 | Register Voter | Enter fictional voter ID and name |
| 4 | Cast Vote | Enter voter ID, select candidate ID and confirm |
| 5 | View Results | Inspect totals and the lead |
| 6 | Exit | End the session |

## Installation Guide

Run from the project directory with a C11 compiler. On Windows use MinGW-w64 with its bin directory on PATH. On Linux install GCC and G++ from your distribution. On macOS install the Command Line Tools with `xcode-select --install`. With Clang, substitute `clang` for `gcc`. 

Install Git for cloning. From a terminal, use the following commands. If you already have the repository, navigate to the same folder.

```sh
git clone https://github.com/jitacm/15-days-dev-c-cpp.git
cd 15-days-dev-c-cpp/VoteTrack
gcc --version
```

## Compilation Instructions

Compile directly from the folder containing the Makefile.

```sh
gcc -std=c11 -Wall -Wextra -Wpedantic -Iinclude src/main.c src/election.c src/utils.c -o votetrack
```

Alternatively, run `make` or `mingw32-make` on Windows with MinGW Make. Force a rebuild with `make -B`. To use Clang with Make, run `make -B CC=clang`.

**Windows PowerShell**

```powershell
.\votetrack.exe
```

**Linux and macOS**

```sh
./votetrack
```

## How to Use

Register candidate 1, Ira Bell, Maple with option 1. Check 2. Use 3 for voter 11, Lee Rai. Enter 4, 11, 1 and y. Check 5. Register a second candidate and voter as shown below to test a tie.

Press Enter after each input. Confirm with y or Y. Other responses decline the action.

## Sample Input and Output

Enter these values in sequence. The captured output omits repeated menus and the closing message. Piped input leaves adjacent prompts on the same line.

```text
1 → 1 → Ira Bell → Maple → 3 → 11 → Lee Rai → 4 → 11 → 1 → y → 1 → 2 → Sam Noor → Cedar → 3 → 12 → Ash Day → 4 → 12 → 2 → y → 5 → 6
```

```text
Candidate ID: Candidate name: Group: Candidate registered.
Fictional voter ID: Voter name: Voter registered.
Voter ID: ID      Candidate                       Group
1       Ira Bell                        Maple
Candidate ID: Selection: Ira Bell
Submit vote [y/N]: Vote recorded.
Candidate ID: Candidate name: Group: Candidate registered.
Fictional voter ID: Voter name: Voter registered.
Voter ID: ID      Candidate                       Group
1       Ira Bell                        Maple
2       Sam Noor                        Cedar
Candidate ID: Selection: Sam Noor
Submit vote [y/N]: Vote recorded.
ID      Votes   Share   Candidate
1       1       50.0%   Ira Bell
2       1       50.0%   Sam Noor
Tie:
Ira Bell (ID 1)
Sam Noor (ID 2)
```

**Invalid input example** in a fresh session. Enter `1 → 1 → Ira Bell → Maple → 3 → 11 → Lee Rai → 4 → 11 → 9 → 6`. The program reports the following message.

```text
Unknown candidate.
```

## Algorithms and Business Logic

Track the largest count and the number of candidates at that count. A larger tally resets the leader count. A second pass prints matching candidates. Counts 1, 1 give a tie. Counts 0, 0 give no winner.

A share divides a candidate's votes by all votes cast and rounds to one decimal place. Registered voters who have not voted are not counted. Rounded shares may not add up to exactly 100%. With no votes cast the share column shows `-`.

## Time and Space Complexity

For C candidates and V voters, casting takes O(V + C), results O(C) and registration O(C) or O(V) for duplicate checks. Space is O(C + V) with O(1) working storage.

## Sample Data

[data/election.txt](data/election.txt) — Two pipe-separated sections list candidates and voters for manual entry. They contain no preferences. Restarting clears registrations, totals and participation flags.

```text
Candidate ID|Name|Group
1|Ira Bell|Maple
2|Sam Noor|Cedar

Voter ID|Name
11|Lee Rai
12|Ash Day
```

## Error Handling

Use IDs from 1 to 999999, unique within each list. Names allow 30 bytes and groups 20. Capacity is 30 candidates and 500 voters. Invalid selections consume no vote. Files are unnecessary at runtime.

An unconfirmed selection leaves both counters and eligibility unchanged.

## Testing Instructions

Build with warnings enabled. Replay the walkthrough and compare with the captured output. Restart for each row in [the manual test plan](tests/TEST_CASES.md). Use a disposable copy for file changes.

The recorded Linux runs cover 17 scenarios. Address and undefined-behavior checks ran with leak detection disabled. Windows and macOS runs remain unverified.

## Contribution Opportunities

The [contribution guide](CONTRIBUTING.md) describes 25 proposals with acceptance checks. Examples by area include the following.

- **Core functionality** — Find a candidate.
- **Algorithms** — Vote shares.
- **Data structures** — Election phases.
- **File handling** — Export totals.
- **Testing** — Exercise ties.
- **Performance optimization** — Accelerate voter lookup.
- **Documentation** — Explain election privacy limits.

## Future Enhancements

An explicit polling phase could freeze the candidate list. A separate aggregate export could support classroom comparisons.

## Known Limitations

Registration remains open throughout a session. The terminal displays selections. A numeric ID provides no authentication, secrecy or election security.

## Troubleshooting

| Symptom | Check |
|---|---|
| Compiler missing or wrong standard | Run `gcc --version` and check PATH. Keep `-std=c11`. |
| Header missing or unresolved symbol | Build in VoteTrack with `-Iinclude` and all three source files. |
| Sample path missing | Verify [data/election.txt](data/election.txt) relative to the project folder. Two pipe-separated sections list candidates and voters for manual entry. |
| Permission denied | Build in a writable directory and check executable permissions. Use writable copies for file tests. |
| Input rejected | Use IDs from 1 to 999999, unique within each list. Names allow 30 bytes and groups 20. Capacity is 30 candidates and 500 voters. Invalid selections consume no vote. Files are unnecessary at runtime. |

## Frequently Asked Questions

**Can two candidates share a name?**

Yes. Use the displayed IDs to distinguish them.

**Where is the ballot history?**

There is none. A voter record contains no chosen candidate field.

## Contributing

See [CONTRIBUTING.md](CONTRIBUTING.md) for setup, issue templates and review guidance. Original proposals and contributions across projects are welcome. Your pull request serves as your submission.

## Learning Resources

- [C standard library reference](https://en.cppreference.com/w/c)
- [C arrays](https://en.cppreference.com/w/c/language/array)
- [Open Data Structures](https://opendatastructures.org/) for array operations and search costs
- [OpenDSA](https://opendsa.org/) for algorithm exercises

## Acknowledgements

JIT ACM Student Chapter · 15 Days Dev Challenge 2026. Thanks to the maintainers of cppreference and Open Data Structures for their public learning materials.

