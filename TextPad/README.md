![TextPad banner](assets/banner.svg)

# TextPad — Command-Line Text Editor

<kbd>C++</kbd> <kbd>C++17</kbd> <kbd>g++ / Clang</kbd> <kbd>Windows · Linux · macOS</kbd>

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

TextPad keeps one editable plain-text document in memory. Inspect line numbers, change individual rows and save a copy using ordinary terminal prompts. The sample contains three field notes.

## Problem Statement

An unsuccessful open can lose unsaved text if the current document is cleared too early. TextPad reads into a temporary vector and checks whether existing edits may be discarded before replacing the buffer.

## Project Objectives

- Preserve blank lines and spacing.
- Validate one-based line numbers.
- Ask before overwriting files or discarding edits.

## Real-World Applications

Editing short notes in a terminal, rehearsing safe file workflows and exploring in-memory document models.

## Learning Outcomes

Observe how a vector shifts after erasure and how stream checks and a dirty flag protect the active document.

## Technology Stack

| Technology | Purpose | Use in TextPad |
|---|---|---|
| C++17 | Program structure | TextEditor module and the menu |
| Standard streams and strings | Text input | getline and istringstream check complete responses |
| Vectors and filesystem | Data management | Preserve blank lines and spacing |
| g++ and optional Make | Build | Compile the four translation units together |

## Programming Concepts

An iterator identifies a position in the vector. Adding a validated zero-based offset locates the string to erase.

```cpp
lines.erase(lines.begin() + i);
```

A failed terminal read throws EndInput. The menu catches it so nested operations can stop without treating EOF as another choice.

## System Architecture

TextEditor owns the lines, filename and dirty state. open stages incoming rows. edit and removeLine use selectLine. save writes rows, closes the stream and then updates the filename and dirty flag.

## Application Workflow

```mermaid
flowchart TD
    A["Open file"] --> B{"Readable plain text?"}
    B -->|No| X["Keep current buffer"]
    B -->|Yes| C["Stage incoming lines"]
    C --> D["Review current buffer"]
    D --> E["Check dirty flag"]
    E --> F{"Replacement allowed?"}
    F -->|Yes| G["Swap documents"]
    F -->|No| H["Keep current buffer"]
    
```

## Data Structures

| Type and field | Data type | Role | Example |
|---|---|---|---|
| `TextEditor.lines` | `vector<string>` | `Document rows` | `Field notes` |
| `TextEditor.filename` | `string` | `Current path` | `data/notes.txt` |
| `TextEditor.dirty` | `bool` | `Unsaved edits` | `true` |

## Project Folder Structure

- **include/** — TextEditor.hpp, TextSearch.hpp, Utils.hpp
- **src/** — main.cpp, TextEditor.cpp, TextSearch.cpp, Utils.cpp
- **data/** — notes.txt
- **assets/** — banner.svg
- **tests/** — TEST_CASES.md, test_text_search.cpp
- **Project root** — README.md, CONTRIBUTING.md, Makefile and .gitignore

## File-by-File Explanation

| File | Responsibility |
|---|---|
| [src/main.cpp](src/main.cpp) | Welcome screen, choice dispatch and session exit. |
| [src/TextEditor.cpp](src/TextEditor.cpp) | TextEditor owns the lines, filename and dirty state. open stages incoming rows. edit and removeLine use selectLine. save writes rows, closes the stream and then updates the filename and dirty flag. |
| [include/TextEditor.hpp](include/TextEditor.hpp) | Types and public operations for TextEditor. |
| [src/TextSearch.cpp](src/TextSearch.cpp), [include/TextSearch.hpp](include/TextSearch.hpp) | Matching and replacement rules, separate from the menu. |
| [include/Utils.hpp](include/Utils.hpp) | Declarations for shared input functions. |
| [src/Utils.cpp](src/Utils.cpp) | Line reading, numeric limits and yes/no confirmation. |
| [data/notes.txt](data/notes.txt) | Open data/notes.txt directly. Each physical line becomes a separate string. Saved files persist. Unsaved edits, current path and cursor-free session state disappear on exit. |
| [assets/banner.svg](assets/banner.svg) | Local vector artwork for this guide. |
| [tests/TEST_CASES.md](tests/TEST_CASES.md) | Reproducible terminal sessions and verification status. |
| [tests/test_text_search.cpp](tests/test_text_search.cpp) | Automated checks for matching and replacement. |
| [Makefile](Makefile) | Build target and header dependencies. |
| [.gitignore](.gitignore) | Local compiler and editor artifacts. |
| [README.md](README.md) | Build guide and worked example. |
| [CONTRIBUTING.md](CONTRIBUTING.md) | Proposals, review workflow and issue templates. |

## Existing Features

| Menu | Action | Behavior |
|---|---|---|
| 1 | New Document | Start with an empty unnamed buffer |
| 2 | Open Document | Read a plain-text path |
| 3 | View Document | Display numbered rows |
| 4 | Add Line | Append one line including a blank line |
| 5 | Edit Line | Enter a row number and replacement |
| 6 | Delete Line | Select a row and confirm removal |
| 7 | Save | Write current path or request one |
| 8 | Save As | Choose another destination |
| 9 | Exit | End the session after reviewing unsaved edits |
| 10 | Find Text | List each matching line and its number of matches |
| 11 | Replace All | Count the matches, then replace them after confirmation |

## Installation Guide

Run from the project directory with a C++17 compiler. On Windows use MinGW-w64 with its bin directory on PATH. On Linux install GCC and G++ from your distribution. On macOS install the Command Line Tools with `xcode-select --install`. With Clang, substitute `clang++` for `g++`. Use a recent toolchain with C++17 filesystem support.

Install Git for cloning. From a terminal, use the following commands. If you already have the repository, navigate to the same folder.

```sh
git clone https://github.com/jitacm/15-days-dev-c-cpp.git
cd 15-days-dev-c-cpp/TextPad
g++ --version
```

## Compilation Instructions

Compile directly from the folder containing the Makefile.

```sh
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude src/main.cpp src/TextEditor.cpp src/TextSearch.cpp src/Utils.cpp -o textpad
```

Alternatively, run `make` or `mingw32-make` on Windows with MinGW Make. Force a rebuild with `make -B`. To use Clang with Make, run `make -B CXX=clang++`.

**Windows PowerShell**

```powershell
.\textpad.exe
```

**Linux and macOS**

```sh
./textpad
```

## How to Use

Choose 1, then 2 and data/notes.txt. Inspect 3. Append a note with 4. Use 5 to revise row 2. Delete row 3 with 6 and y. Save a copy with 8 and draft.txt. After editing, use 7 and confirm overwrite. Use 9 to exit.

Press Enter after each input. Confirm with y or Y. Other responses decline the action.

## Sample Input and Output

Enter these values in sequence. The captured output omits repeated menus and the closing message. Piped input leaves adjacent prompts on the same line.

```text
2 → data/notes.txt → 3 → 9
```

```text
Open path: Opened 3 lines.
1 | Field notes
    2 | Meet at the east gate.
    3 | Bring a notebook.
```

**Invalid input example** in a fresh session. Enter `2 → missing.txt → 9`. The program reports the following message.

```text
File missing or inaccessible.
```

## Algorithms and Business Logic

Visible row k maps to index k − 1. Removing line 2 from three lines shifts the old third line into position 2. Save writes each row followed by a newline. The displayed numbers never enter the file.

Searches are literal, run left to right and do not overlap. Searching `aa` in `aaaa` finds two matches. Spaces count, and an empty search is refused. Ignoring case affects the letters A to Z only. Replacement text is not searched again, so replacing `a` with `aa` doubles each `a` once. Leave the replacement empty to delete every match.

## Time and Space Complexity

For B text bytes and L lines, reading, viewing and saving take O(B + L). Appending costs amortized O(length of new text + 1). Deletion shifts O(L) strings. Storage is O(B + L), plus the incoming document during open.

## Sample Data

[data/notes.txt](data/notes.txt) — Open data/notes.txt directly. Each physical line becomes a separate string. Saved files persist. Unsaved edits, current path and cursor-free session state disappear on exit.

```text
Field notes
Meet at the east gate.
Bring a notebook.
```

## Error Handling

Use lines 1 through the displayed count. Missing files preserve current edits. Directories and symbolic links are refused as save targets. NUL and escape bytes are rejected in documents. EOF ends the session, so save before closing input.

A failed open leaves the current buffer intact. Save As can redirect a failed write.

## Testing Instructions

Run `make test`, or `mingw32-make test` on Windows, to check the search rules. Without Make, use the following command and run the program it creates.

```sh
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude tests/test_text_search.cpp src/TextSearch.cpp -o textsearch_test
```

Build with warnings enabled. Replay the walkthrough and compare with the captured output. Restart for each row in [the manual test plan](tests/TEST_CASES.md). Use a disposable copy for file changes.

The recorded Linux runs cover the first 18 scenarios. Address and undefined-behavior checks ran with leak detection disabled. The search scenarios were replayed on Windows with Clang. macOS runs remain unverified.

## Contribution Opportunities

The [contribution guide](CONTRIBUTING.md) describes 30 proposals with acceptance checks. Examples by area include the following.

- **Core functionality** — Duplicate a line.
- **Algorithms** — Count words.
- **Data structures** — Clipboard copy.
- **File handling** — Statistics export.
- **Testing** — Exercise overwrite refusal.
- **Performance optimization** — Measure long-line editing.
- **Documentation** — Document newline behavior.

## Future Enhancements

Reversible edits could support undo and redo. Recovery snapshots could protect work between explicit saves.

## Known Limitations

At most 100000 lines and 512 bytes per entered path. Files must fit in memory. Saving normalizes line endings and adds a final newline to nonempty content. Overwriting writes directly, so a disk failure could leave a partial file. Use copies for practice.

## Troubleshooting

| Symptom | Check |
|---|---|
| Compiler missing or wrong standard | Run `g++ --version` and check PATH. Keep `-std=c++17`. |
| Header missing or unresolved symbol | Build in TextPad with `-Iinclude` and all four source files. |
| Sample path missing | Verify [data/notes.txt](data/notes.txt) relative to the project folder. Open data/notes. |
| Permission denied | Build in a writable directory and check executable permissions. Use writable copies for file tests. |
| Input rejected | Use lines 1 through the displayed count. Missing files preserve current edits. Directories and symbolic links are refused as save targets. NUL and escape bytes are rejected in documents. EOF ends the session, so save before closing input. |

## Frequently Asked Questions

**Why is Save asking again?**

Every existing destination needs explicit overwrite confirmation.

**Can I preserve spaces?**

Yes. Text rows retain spaces. Paths are trimmed at both ends.

## Contributing

See [CONTRIBUTING.md](CONTRIBUTING.md) for setup, issue templates and review guidance. Original proposals and contributions across projects are welcome. Your pull request serves as your submission.

## Learning Resources

- [C++ standard library reference](https://en.cppreference.com/w/cpp)
- [File streams](https://en.cppreference.com/w/cpp/io/basic_ifstream)
- [Open Data Structures](https://opendatastructures.org/) for array operations and search costs
- [OpenDSA](https://opendsa.org/) for algorithm exercises

## Acknowledgements

JIT ACM Student Chapter · 15 Days Dev Challenge 2026. Thanks to the maintainers of cppreference and Open Data Structures for their public learning materials.

