![TextPad banner](assets/banner.svg)

# TextPad — Command-Line Text Editor

<kbd>C++</kbd> <kbd>C++17</kbd> <kbd>g++ / Clang</kbd> <kbd>Windows · Linux · macOS</kbd>

## Project Overview

TextPad keeps one editable plain-text document in memory. Inspect line numbers, change individual rows, search for literal text and save a copy using ordinary terminal prompts. The sample contains three field notes.

## Problem Statement

An unsuccessful open can lose unsaved text if the current document is cleared too early. TextPad reads into a temporary vector and checks whether existing edits may be discarded before replacing the buffer.

## Project Objectives

- Preserve blank lines and spacing.
- Validate one-based line numbers.
- Ask before overwriting files or discarding edits.
- Find literal text and report each matching line once.

## Technology Stack

| Technology | Purpose | Use in TextPad |
|---|---|---|
| C++17 | Program structure | TextEditor module and the menu |
| Standard streams and strings | Text input | getline and string matching |
| Vectors and filesystem | Data management | Preserve rows and spacing |
| g++ and optional Make | Build | Compile the three translation units together |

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
| 9 | Find Text | Search literal text and list matching line numbers |
| 10 | Exit | End the session after reviewing unsaved edits |

## Find Text

Choose **9. Find Text**, enter a non-empty query, and TextPad checks every document row using literal substring matching. Each matching row is displayed once, even if the query appears multiple times on that row. Search does not change the document or its unsaved status.

Example using `data/notes.txt`:

```text
Choice: 9
Search text: east
Match on line 2 | Meet at the east gate.
Found 1 matching line(s).
```

An empty query is rejected. If no row contains the query, TextPad displays `No matches found.`.

## Installation and Compilation

Run from the project directory with a C++17 compiler. On Windows use MinGW-w64 with its bin directory on PATH. On Linux install GCC and G++ from your distribution. On macOS install the Command Line Tools with `xcode-select --install`. With Clang, substitute `clang++` for `g++`.

```sh
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude src/main.cpp src/TextEditor.cpp src/Utils.cpp -o textpad
```

Alternatively, run `make` or `mingw32-make` on Windows with MinGW Make.

**Windows PowerShell:** `.\\textpad.exe`

**Linux and macOS:** `./textpad`

## How to Use

Open the sample with menu option 2 and enter `data/notes.txt`. Choose 9 to search, then enter a word such as `east`. Use 3 to view the document, 4 to append a line, 5 to edit a line, 6 to delete a line, and 7 or 8 to save. Choose 10 to exit.

## Error Handling

Use lines 1 through the displayed count. Missing files preserve current edits. Directories and symbolic links are refused as save targets. NUL and escape bytes are rejected in documents. Empty search text is rejected. EOF ends the session, so save before closing input.

## Testing Instructions

Build with warnings enabled. Replay the walkthrough and compare with the captured output. Restart for each row in [the manual test plan](tests/TEST_CASES.md). Use a disposable copy for file changes. The new search scenarios cover a match, repeated occurrences on one row, an empty query and a query with no results; run these locally before treating them as verified.

## Project Folder Structure

- **include/** — TextEditor.hpp, Utils.hpp
- **src/** — main.cpp, TextEditor.cpp, Utils.cpp
- **data/** — notes.txt
- **assets/** — banner.svg
- **tests/** — TEST_CASES.md
- **Project root** — README.md, CONTRIBUTING.md, Makefile and .gitignore

## Contributing

See [CONTRIBUTING.md](CONTRIBUTING.md) for setup, issue templates and review guidance. Original proposals and contributions across projects are welcome. Your pull request serves as your submission.

## Acknowledgements

JIT ACM Student Chapter · 15 Days Dev Challenge 2026.
