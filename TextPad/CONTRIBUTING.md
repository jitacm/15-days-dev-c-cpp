# Contributing to TextPad

Welcome to the JIT ACM Student Chapter community. TextPad keeps one editable plain-text document in memory. Inspect line numbers, change individual rows and save a copy using ordinary terminal prompts. The sample contains three field notes.

Contributions across features and projects are welcome. Suggest original ideas, extend the proposals below and share improvements through issues and pull requests. **Your pull request is your submission.**

## Development environment and Git workflow

Run from the project directory with a C++17 compiler. On Windows use MinGW-w64 with its bin directory on PATH. On Linux install GCC and G++ from your distribution. On macOS install the Command Line Tools with `xcode-select --install`. With Clang, substitute `clang++` for `g++`. Use a recent toolchain with C++17 filesystem support.

Fork [the repository](https://github.com/jitacm/15-days-dev-c-cpp) with GitHub’s Fork button. Replace YOUR-USERNAME with your account name. Clone your fork, enter the project folder and create a branch.

```sh
git clone https://github.com/YOUR-USERNAME/15-days-dev-c-cpp.git
cd 15-days-dev-c-cpp/TextPad
git switch -c feature/textpad-undo-redo
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude src/main.cpp src/TextEditor.cpp src/TextSearch.cpp src/Utils.cpp -o textpad
```

Use descriptive lowercase branch names such as `feature/textpad-topic`, `fix/textpad-topic` and `docs/textpad-topic`. Start with `./textpad` or `.\textpad.exe` in PowerShell.

## Understanding the code

TextEditor owns the lines, filename and dirty state. open stages incoming rows. edit and removeLine use selectLine. save writes rows, closes the stream and then updates the filename and dirty flag.

Start with [src/main.cpp](src/main.cpp), then compare [include/TextEditor.hpp](include/TextEditor.hpp) with [src/TextEditor.cpp](src/TextEditor.cpp). Inspect [src/Utils.cpp](src/Utils.cpp) for input handling. Keep this behavior in mind during review.

Visible row k maps to index k − 1. Removing line 2 from three lines shifts the old third line into position 2. Save writes each row followed by a newline. The displayed numbers never enter the file.

## Coding and documentation standards

- **C++17** — Use standard headers, four spaces, descriptive lower camel case verbs for functions and PascalCase for record types. Keep terminal prompts outside reusable calculations where practical.
- **Headers** — Retain include guards. Declare public operations in the relevant header and keep private helpers in the implementation. Include what each file uses.
- **Memory** — Use containers and scoped streams. Avoid keeping iterators or references across vector insertion and erasure.
- **Validation** — Use lines 1 through the displayed count. Missing files preserve current edits. Directories and symbolic links are refused as save targets. NUL and escape bytes are rejected in documents. EOF ends the session, so save before closing input. Test EOF midway through each new prompt sequence.
- **Files** — Work with relative project paths and disposable test data. Check reads and writes, release handles and ask before replacing existing work. Open data/notes.txt directly. Each physical line becomes a separate string. Saved files persist. Unsaved edits, current path and cursor-free session state disappear on exit.
- **Documentation** — Update [the guide](README.md) and [test cases](tests/TEST_CASES.md) when changing a prompt, file format or observable result. Use fictional examples and distinguish proposals from working commands.

## Contribution catalog

These 30 proposals describe future work. The suggested approach is a starting point. Keep changes portable and explain design trade-offs.

## Beginner opportunities

### Core functionality · Beginner

#### Find text

**Beginner · Core functionality**  
Show matching line numbers for a literal query.

- **Expected behavior and acceptance check** — Repeated matches on one line report that line once, empty queries are rejected.
- **Suggested files** — [src/TextEditor.cpp](src/TextEditor.cpp), [include/TextEditor.hpp](include/TextEditor.hpp), [src/main.cpp](src/main.cpp).
- **Suggested approach** — Use string matching on individual rows.
- **Additional edge case** — query longer than a row.

#### Duplicate a line

**Beginner · Core functionality**  
Insert a copy directly after the selected line.

- **Expected behavior and acceptance check** — Duplicating the final line preserves its spaces and respects the line limit.
- **Suggested files** — [src/TextEditor.cpp](src/TextEditor.cpp), [include/TextEditor.hpp](include/TextEditor.hpp), [src/main.cpp](src/main.cpp).
- **Suggested approach** — Copy the selected value before growing the vector.
- **Additional edge case** — blank source row.

### Algorithms · Beginner

#### Count words

**Beginner · Algorithms**  
Document whitespace boundaries and count tokens without changing lines.

- **Expected behavior and acceptance check** — Repeated spaces and tabs between two words still count two.
- **Suggested files** — [src/TextEditor.cpp](src/TextEditor.cpp), [include/TextEditor.hpp](include/TextEditor.hpp).
- **Suggested approach** — Define what counts as a separator.
- **Additional edge case** — whitespace-only line.

### User experience · Beginner

#### Jump to line

**Beginner · User experience**  
Preview a short window around a requested line.

- **Expected behavior and acceptance check** — The first and last lines never produce invalid neighbors.
- **Suggested files** — [src/main.cpp](src/main.cpp), [src/TextEditor.cpp](src/TextEditor.cpp).
- **Suggested approach** — Bound both sides of the preview window.
- **Additional edge case** — one-line file.

### Documentation · Beginner

#### Document newline behavior

**Beginner · Documentation**  
Show how an unterminated last line changes after saving.

- **Expected behavior and acceptance check** — Include an empty file and a file containing one blank line.
- **Suggested files** — [README.md](README.md), [data/notes.txt](data/notes.txt).
- **Suggested approach** — Compare bytes before and after a save.
- **Additional edge case** — empty final row.

### Testing · Beginner

#### Exercise overwrite refusal

**Beginner · Testing**  
Create disposable text fixtures and compare destination bytes before and after refusal.

- **Expected behavior and acceptance check** — A declined Save As preserves both files and the active name.
- **Suggested files** — [tests/TEST_CASES.md](tests/TEST_CASES.md), [src/TextEditor.cpp](src/TextEditor.cpp).
- **Suggested approach** — Use a fresh destination for each replay.
- **Additional edge case** — same path under a different spelling.

### Error handling · Beginner

#### Explain write failures

**Beginner · Error handling**  
Distinguish missing parents and non-file targets using portable error codes.

- **Expected behavior and acceptance check** — Each failure leaves the document marked unsaved.
- **Suggested files** — [src/TextEditor.cpp](src/TextEditor.cpp), [src/Utils.cpp](src/Utils.cpp).
- **Suggested approach** — Keep the old filename until close succeeds.
- **Additional edge case** — read-only parent directory.

### Input validation · Beginner

#### Check filename endings

**Beginner · Input validation**  
Warn before saving plain text under an unexpected extension.

- **Expected behavior and acceptance check** — A dotted directory is handled separately from the final suffix.
- **Suggested files** — [src/Utils.cpp](src/Utils.cpp), [src/TextEditor.cpp](src/TextEditor.cpp).
- **Suggested approach** — Examine just the final filename component.
- **Additional edge case** — hidden file with no suffix.

## Intermediate opportunities

### Core functionality · Intermediate

#### Insert at position

**Intermediate · Core functionality**  
Allow insertion before a selected row or after the final row.

- **Expected behavior and acceptance check** — Insertion at position one works on an empty document.
- **Suggested files** — [src/TextEditor.cpp](src/TextEditor.cpp), [include/TextEditor.hpp](include/TextEditor.hpp), [src/main.cpp](src/main.cpp).
- **Suggested approach** — Map visible positions to vector boundaries.
- **Additional edge case** — append after the last line.

#### Move lines

**Intermediate · Core functionality**  
Define destination numbering after removing the selected text.

- **Expected behavior and acceptance check** — Moving a block to the bottom preserves internal order.
- **Suggested files** — [src/TextEditor.cpp](src/TextEditor.cpp), [include/TextEditor.hpp](include/TextEditor.hpp), [src/main.cpp](src/main.cpp).
- **Suggested approach** — Document source and destination coordinates.
- **Additional edge case** — target within source block.

#### Paste lines

**Intermediate · Core functionality**  
Validate destination and projected document size before placing clipboard lines.

- **Expected behavior and acceptance check** — An empty clipboard leaves the dirty flag unchanged.
- **Suggested files** — [src/TextEditor.cpp](src/TextEditor.cpp), [include/TextEditor.hpp](include/TextEditor.hpp), [src/main.cpp](src/main.cpp).
- **Suggested approach** — Validate the projected row count before inserting.
- **Additional edge case** — paste exactly to capacity.

#### Count paragraphs

**Intermediate · Core functionality**  
Define blank-line separators and display paragraph counts.

- **Expected behavior and acceptance check** — Multiple blank lines at both ends do not create empty paragraphs.
- **Suggested files** — [src/TextEditor.cpp](src/TextEditor.cpp), [include/TextEditor.hpp](include/TextEditor.hpp), [src/main.cpp](src/main.cpp).
- **Suggested approach** — Track transitions between blank and nonblank lines.
- **Additional edge case** — document containing only blanks.

### Data structures · Intermediate

#### Clipboard copy

**Intermediate · Data structures**  
Store a selected line range separately from the document.

- **Expected behavior and acceptance check** — Editing a source line after copying leaves the clipboard unchanged.
- **Suggested files** — [src/TextEditor.cpp](src/TextEditor.cpp), [include/TextEditor.hpp](include/TextEditor.hpp).
- **Suggested approach** — Keep clipboard ownership independent of the lines vector.
- **Additional edge case** — copy an empty line.

#### Cut a selection

**Intermediate · Data structures**  
Confirm removal after staging a valid range in the clipboard.

- **Expected behavior and acceptance check** — A reversed range leaves content and the old clipboard intact.
- **Suggested files** — [src/TextEditor.cpp](src/TextEditor.cpp), [include/TextEditor.hpp](include/TextEditor.hpp).
- **Suggested approach** — Check both endpoints before removing text.
- **Additional edge case** — entire document selected.

### Algorithms · Intermediate

#### Replace a match

**Intermediate · Algorithms**  
Preview a selected occurrence with its line and column.

- **Expected behavior and acceptance check** — Changing the second occurrence preserves the first and spaces.
- **Suggested files** — [src/TextEditor.cpp](src/TextEditor.cpp), [include/TextEditor.hpp](include/TextEditor.hpp).
- **Suggested approach** — Index occurrences within the selected row.
- **Additional edge case** — adjacent matching words.

#### Replace all

**Intermediate · Algorithms**  
Specify non-overlapping matches and guard empty search terms.

- **Expected behavior and acceptance check** — Replacing a with aa terminates with exactly twice the original a count.
- **Suggested files** — [src/TextEditor.cpp](src/TextEditor.cpp), [include/TextEditor.hpp](include/TextEditor.hpp).
- **Suggested approach** — Define whether newly inserted text is eligible.
- **Additional edge case** — replacement contains the query.

#### Case-insensitive search

**Intermediate · Algorithms**  
Add a documented ASCII matching mode that preserves original text.

- **Expected behavior and acceptance check** — Mixed-case matches work without modifying bytes outside ASCII.
- **Suggested files** — [src/TextEditor.cpp](src/TextEditor.cpp), [include/TextEditor.hpp](include/TextEditor.hpp).
- **Suggested approach** — Compare folded copies while preserving offsets.
- **Additional edge case** — ASCII punctuation.

#### Remove duplicate lines

**Intermediate · Algorithms**  
Retain first occurrences and preview the number of deletions.

- **Expected behavior and acceptance check** — Duplicate blank rows collapse while distinct spacing remains significant.
- **Suggested files** — [src/TextEditor.cpp](src/TextEditor.cpp), [include/TextEditor.hpp](include/TextEditor.hpp).
- **Suggested approach** — State whether leading spaces affect equality.
- **Additional edge case** — repeated last row.

#### Sort a selection

**Intermediate · Algorithms**  
Sort a validated interval with a documented comparison order.

- **Expected behavior and acceptance check** — Rows outside the interval remain byte-identical.
- **Suggested files** — [src/TextEditor.cpp](src/TextEditor.cpp), [include/TextEditor.hpp](include/TextEditor.hpp).
- **Suggested approach** — Bound sorting iterators to the chosen interval.
- **Additional edge case** — single-row selection.

### User experience · Intermediate

#### Bookmarks

**Intermediate · User experience**  
Label frequently visited lines and adjust positions after edits.

- **Expected behavior and acceptance check** — Deleting a bookmarked line removes or relocates its marker predictably.
- **Suggested files** — [src/main.cpp](src/main.cpp), [src/TextEditor.cpp](src/TextEditor.cpp).
- **Suggested approach** — Document how markers follow moved rows.
- **Additional edge case** — two marks on the same line.

### Performance optimization · Intermediate

#### Measure long-line editing

**Intermediate · Performance optimization**  
Compare repeated vector edits with a buffered strategy on fixed fixtures.

- **Expected behavior and acceptance check** — Report workload and memory trade-offs and confirm equal final content.
- **Suggested files** — [src/TextEditor.cpp](src/TextEditor.cpp), [include/TextEditor.hpp](include/TextEditor.hpp).
- **Suggested approach** — Separate file I/O time from editing time.
- **Additional edge case** — very long first line.

### Code quality · Intermediate

#### Separate document operations

**Intermediate · Code quality**  
Move vector edits into methods independent of terminal prompts.

- **Expected behavior and acceptance check** — Insert and delete operations can be exercised with in-memory strings.
- **Suggested files** — [src/TextEditor.cpp](src/TextEditor.cpp), [include/TextEditor.hpp](include/TextEditor.hpp).
- **Suggested approach** — Return a result that callers can inspect without printing.
- **Additional edge case** — invalid deletion index.

### File handling · Intermediate

#### Statistics export

**Intermediate · File handling**  
Write document metrics to a different confirmed destination.

- **Expected behavior and acceptance check** — The source file cannot be selected as its own statistics report.
- **Suggested files** — [src/TextEditor.cpp](src/TextEditor.cpp), [include/TextEditor.hpp](include/TextEditor.hpp), [README.md](README.md).
- **Suggested approach** — Compare destination and active paths before writing.
- **Additional edge case** — destination aliases the open file.

## Advanced opportunities

### Data structures · Advanced

#### Undo and redo

**Advanced · Data structures**  
Track reversible edits and the last saved revision with bounded history.

- **Expected behavior and acceptance check** — Undo back to saved state clears the marker and a new edit invalidates redo.
- **Suggested files** — [src/TextEditor.cpp](src/TextEditor.cpp), [include/TextEditor.hpp](include/TextEditor.hpp).
- **Suggested approach** — Identify the saved revision independently of history size.
- **Additional edge case** — history limit reached.

#### Multiple buffers

**Advanced · Data structures**  
Maintain independent filenames, contents and dirty states while switching documents.

- **Expected behavior and acceptance check** — Closing a clean buffer cannot discard edits in a different buffer.
- **Suggested files** — [src/TextEditor.cpp](src/TextEditor.cpp), [include/TextEditor.hpp](include/TextEditor.hpp).
- **Suggested approach** — Keep each buffer state in a separate record.
- **Additional edge case** — two files with the same basename.

### Algorithms · Advanced

#### Preserve line endings

**Advanced · Algorithms**  
Track final newline presence and original separator style during reads.

- **Expected behavior and acceptance check** — Round-trip CRLF and LF files without adding a trailing newline.
- **Suggested files** — [src/TextEditor.cpp](src/TextEditor.cpp), [include/TextEditor.hpp](include/TextEditor.hpp).
- **Suggested approach** — Inspect physical line endings while reading.
- **Additional edge case** — mixed newline styles.

### Testing · Advanced

#### Replay editor histories

**Advanced · Testing**  
Run seeded edit sequences against a simple reference document.

- **Expected behavior and acceptance check** — Check text and saved status after every step including failed opens.
- **Suggested files** — [tests/TEST_CASES.md](tests/TEST_CASES.md), [src/TextEditor.cpp](src/TextEditor.cpp).
- **Suggested approach** — Keep replay logs independent of actual user documents.
- **Additional edge case** — EOF during an edit.

### File handling · Advanced

#### Create backups

**Advanced · File handling**  
Preserve the old destination before overwriting a modified document.

- **Expected behavior and acceptance check** — A failed backup cannot truncate the source.
- **Suggested files** — [src/TextEditor.cpp](src/TextEditor.cpp), [include/TextEditor.hpp](include/TextEditor.hpp), [README.md](README.md).
- **Suggested approach** — Check the backup stream before opening the target for writing.
- **Additional edge case** — existing backup name.

#### Recovery snapshots

**Advanced · File handling**  
Store a separate recovery copy after a configurable number of edits.

- **Expected behavior and acceptance check** — A stale snapshot is offered for review without replacing newer text.
- **Suggested files** — [src/TextEditor.cpp](src/TextEditor.cpp), [include/TextEditor.hpp](include/TextEditor.hpp), [README.md](README.md).
- **Suggested approach** — Track which source each snapshot belongs to.
- **Additional edge case** — untitled document.

#### Recent documents

**Advanced · File handling**  
Keep a bounded list of successfully opened paths in a local file.

- **Expected behavior and acceptance check** — Repeated paths move to the top and missing files are handled.
- **Suggested files** — [src/TextEditor.cpp](src/TextEditor.cpp), [include/TextEditor.hpp](include/TextEditor.hpp), [README.md](README.md).
- **Suggested approach** — Remove duplicate entries before displaying the list.
- **Additional edge case** — renamed file.

## Compilation and testing

Run the direct command above with warnings enabled, then run `make -B` if Make is available. Replay [the scenarios](tests/TEST_CASES.md) from fresh sessions. Include a normal path, invalid input, boundary values and cancellation where applicable. Check this regression explicitly.

> Why is Save asking again? Every existing destination needs explicit overwrite confirmation.

Record compiler, platform, exact inputs and observed results. Mark any unrun checks honestly. Keep local binaries and personal fixtures out of commits.

## Commits and pull requests

Review `git diff` and stage the relevant paths. Example commit messages are `feat(textpad): add undo redo` and `docs(textpad): explain notes sample data`.

Push with `git push -u origin feature/textpad-undo-redo` if using the example branch. Open **Compare & pull request** against the upstream default branch. Identify TextPad in the title, link relevant issues and include evidence using this template.

```md
## Summary
What changed and why?
## Verification
Compiler and platform
Inputs, expected behavior and observed output
## Compatibility
State or file format changes, limitations and unrun checks
## Related issues
```

### Review checklist

- [ ] Build is warning-free and the existing walkthrough still works.
- [ ] Invalid input and cancellation preserve valid records.
- [ ] New behavior has a reproducible check and accurate documentation.
- [ ] Only intended source files, fixtures and documentation appear in the diff.

## Issue reporting

Search existing discussions for related observations. Use fictional data and identify the project and affected menu action. Paste plain text that another contributor can reproduce.

### Bug report template

```md
Project: TextPad
Compiler, platform and revision:
Starting state and sample files:
Exact input sequence:
Expected result:
Actual result and error text:
Reproduction frequency:
```

### Feature request template

```md
Project: TextPad
User need:
Example interaction:
Expected behavior and boundary cases:
Impact on existing records or files:
Suggested verification:
```

## Community guidelines

Welcome new contributors. Explain feedback with examples, credit prior work and discuss disagreements respectfully. Protect personal information in sample records, terminal logs and issue reports.
