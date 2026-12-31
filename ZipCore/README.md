<div align="center">

![ZipCore Banner](assets/images/banner.svg)

# ZipCore

**Lossless Huffman File Compression & Binary Archiving Utility**

![Language](https://img.shields.io/badge/Language-C%2B%2B-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![Standard](https://img.shields.io/badge/Standard-C%2B%2B17-7C3AED?style=for-the-badge)
![Difficulty](https://img.shields.io/badge/Difficulty-Intermediate--Advanced-06B6D4?style=for-the-badge)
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

**ZipCore** is a standalone C++17 command-line file compression and decompression engine built entirely from first principles using **static Huffman coding**. It supports arbitrary byte streams (`0x00`–`0xFF`)—including plain text, CSV records, Markdown documents, and binary files—packing prefix-free variable-length bit codes into a documented custom `.zcore` binary container and restoring byte-for-byte identical files.

- **Intended Users:** Students, systems developers, and learners studying greedy algorithms, binary trees, priority queues, and bit-level binary I/O.
- **Core Functionality:** Byte frequency profiling, deterministic Huffman tree construction, prefix-free code generation, portable binary archive serialization (`.zcore`), full decompression with validation, and byte-by-byte verification.

![ZipCore Huffman Coding Concept](assets/images/concept.svg)

---

## Problem Statement

Uncompressed text logs, structured datasets, and binary payloads consume excess storage and network bandwidth because fixed-width 8-bit byte encoding allocates just as many bits to frequent symbols (like spaces or `'e'`) as to rare ones.

Lossless compression eliminates statistical redundancy while guaranteeing exact bit-level recovery. Implementing a compressor manually requires solving several interconnected systems problems: counting unsigned 8-bit byte frequencies safely, building an unambiguous prefix-free tree with deterministic tie-breaking, packing arbitrary-length bit sequences into whole bytes, defining a self-describing portable archive header, and rejecting corrupted or truncated inputs cleanly.

---

## Project Objectives

1. **Manual Huffman Implementation:** Implement frequency analysis, min-heap tree construction, and recursive prefix code assignment without external compression libraries.
2. **Bit-Level Binary I/O:** Pack and unpack individual bits MSB-first into `uint8_t` byte buffers via `BitWriter` and `BitReader`.
3. **Portable Custom Archive Format (`.zcore`):** Serialize explicit little-endian integers and frequency tables rather than raw C++ object memory.
4. **Robust Edge-Case Handling:** Support empty files (`0` bytes), single-symbol files (`K = 1`), and arbitrary binary payloads (`0x00`–`0xFF`).
5. **Integrity & Verification:** Reject malformed magic headers, truncated payloads, and inconsistent metadata while offering byte-by-byte verification.

---

## Real-World Applications

- **Archival & Packaging Formats:** Entropy-coding stages inside `DEFLATE` (`gzip`, `zip`, `PNG`), `bzip2`, and `Zstandard` combine Huffman or ANS coding with dictionary transforms.
- **Network & Telemetry Compression:** Reducing serialized text/protocol payload sizes on constrained links.
- **Media Codecs:** Final bitstream entropy coding in JPEG and MP3 pipelines.

> **Educational vs. Production Distinction:** ZipCore produces `.zcore` archives (not `.zip` or `.gz`) using static 2-pass Huffman coding with explicit 9-byte frequency entries. Production formats additionally combine LZ77/LZ78 sliding-window matching, canonical Huffman code-length tables, CRC32 checksums, and multi-member framing.

---

## Learning Outcomes

- Managing recursive binary tree ownership cleanly with `std::unique_ptr<HuffmanNode>` and RAII.
- Constructing deterministic min-heaps via `std::priority_queue` and custom comparators.
- Implementing stateful bit packing (`BitWriter`) and bit unpacking (`BitReader`) across byte boundaries.
- Designing explicit little-endian binary headers independent of compiler struct padding or host endianness.
- Writing exception-safe file pipelines that delete partial outputs upon failure.

---

## Technology Stack

| Component | Specification |
| :--- | :--- |
| **Language** | C++ (ISO C++17) |
| **Compiler** | G++ (`g++ -std=c++17 -Wall -Wextra -Wpedantic`) |
| **Standard Libraries** | `<iostream>`, `<fstream>`, `<vector>`, `<array>`, `<queue>`, `<memory>`, `<chrono>`, `<stdexcept>`, `<iomanip>` |
| **Archive Format** | Custom `.zcore` v1 binary container |
| **Sample Data Formats** | `.txt`, `.csv`, `.bin` |
| **Supported Platforms** | Windows (PowerShell / CMD), Linux, macOS |

---

## Core Programming Concepts

| Concept | Implementation | Source |
| :--- | :--- | :--- |
| **RAII Tree Ownership** | `HuffmanNode` children held via `std::unique_ptr<HuffmanNode>` | [`include/HuffmanNode.hpp`](include/HuffmanNode.hpp) |
| **Min-Heap Priority Queue** | `NodeComparator` orders nodes by `(frequency, minSymbol, order)` | [`src/HuffmanTree.cpp`](src/HuffmanTree.cpp) |
| **Bit Packing & Unpacking** | MSB-first 8-bit shift registers tracking exact padding bits | [`src/BitWriter.cpp`](src/BitWriter.cpp), [`src/BitReader.cpp`](src/BitReader.cpp) |
| **Portable Endian Encoding** | Explicit byte shifts (`writeUint16LE`, `writeUint64LE`, `readUint16LE`, `readUint64LE`) | [`src/Compressor.cpp`](src/Compressor.cpp), [`src/Decompressor.cpp`](src/Decompressor.cpp) |
| **Exception-Safe Cleanup** | `try/catch` removes partial `.zcore` or restored outputs on error | [`src/Compressor.cpp`](src/Compressor.cpp), [`src/Decompressor.cpp`](src/Decompressor.cpp) |

---

## System Architecture

```mermaid
flowchart TB
    CLI["Interactive CLI (src/main.cpp)"] --> FU["FileUtils (src/FileUtils.cpp)"]
    CLI --> HT["HuffmanTree (src/HuffmanTree.cpp)"]
    CLI --> Comp["Compressor (src/Compressor.cpp)"]
    CLI --> Decomp["Decompressor (src/Decompressor.cpp)"]
    Comp --> FU
    Comp --> HT
    Comp --> BW["BitWriter (src/BitWriter.cpp)"]
    Decomp --> HT
    Decomp --> BR["BitReader (src/BitReader.cpp)"]
    Decomp --> FU
    HT --> Node["HuffmanNode (include/HuffmanNode.hpp)"]
```

---

## Application Workflow

```mermaid
flowchart TD
    Start(["Launch ZipCore"]) --> Menu["Display Menu (1-7)"]
    Menu --> Opt{"Option"}
    Opt -->|1| Freq["Analyze Byte Frequencies (0..255)"]
    Opt -->|2| Codes["Build Tree & Display Prefix Codes"]
    Opt -->|3| Cmp["Compress File -> .zcore"]
    Opt -->|4| Dec["Validate Header & Decompress .zcore"]
    Opt -->|5| Ver["Compare Original vs Restored Byte-by-Byte"]
    Opt -->|6| Stat["Display Session Compression/Decompression Stats"]
    Opt -->|7| Exit{"Confirm Exit?"}
    Freq --> Menu
    Codes --> Menu
    Cmp --> Menu
    Dec --> Menu
    Ver --> Menu
    Stat --> Menu
    Exit -->|No| Menu
    Exit -->|Yes| Done(["Exit Cleanly"])
```

---

## Data Structure Explanation

### 1. Frequency Table (`std::array<uint64_t, 256>`)
Fixed 256-slot array indexed directly by `uint8_t` byte values (`0x00`..`0xFF`), guaranteeing $O(1)$ lookup with zero hashing overhead.

### 2. `HuffmanNode` & `HuffmanTree`
Each node holds `symbol`, `frequency`, `minSymbol` (smallest byte value in its subtree for deterministic tie-breaking), `order`, `isLeaf`, and `std::unique_ptr<HuffmanNode>` links (`left`, `right`).

### 3. `.zcore` Binary Archive Layout

| Offset | Size | Field | Description |
| :--- | :--- | :--- | :--- |
| `0` | 4 bytes | Magic | ASCII `'Z'`, `'C'`, `'O'`, `'R'` |
| `4` | 1 byte | Version | Format version (`1`) |
| `5` | 1 byte | Padding Bits | Unused trailing bits in last payload byte (`0..7`) |
| `6` | 8 bytes | Original Size | `uint64_t` little-endian uncompressed byte count |
| `14` | 2 bytes | Symbol Count `K` | `uint16_t` little-endian unique symbols (`0..256`) |
| `16` | `K * 9` bytes | Frequency Entries | Sorted pairs of `(uint8_t symbol, uint64_t frequency)` |
| `16 + K*9` | variable | Bitstream Payload | Packed MSB-first Huffman bits |

---

## Class Diagram

```mermaid
classDiagram
    class HuffmanNode {
        +uint8_t symbol
        +uint64_t frequency
        +uint8_t minSymbol
        +uint32_t order
        +bool isLeaf
        +unique_ptr~HuffmanNode~ left
        +unique_ptr~HuffmanNode~ right
    }

    class HuffmanTree {
        -unique_ptr~HuffmanNode~ root_
        -array~string, 256~ codes_
        +build(frequencies) void
        +isSingleSymbol() bool
        +codeTable() array~string, 256~
        +validatePrefixFree() bool
    }

    class BitWriter {
        -ostream& out_
        -uint8_t buffer_
        -uint8_t bitCount_
        +writeBit(bit) void
        +writeBits(bitString) void
        +flush() uint8_t
    }

    class BitReader {
        -istream& in_
        -uint64_t totalValidBits_
        -uint64_t bitsRead_
        +readBit(bit) bool
        +hasMoreBits() bool
    }

    class Compressor {
        +compressFile(inputPath, outputPath) CompressionStats
    }

    class Decompressor {
        +decompressFile(archivePath, outputPath) DecompressionStats
    }

    class FileUtils {
        +analyzeFrequencies(path) FrequencyReport
        +compareFilesByteByByte(pathA, pathB) VerificationResult
    }

    HuffmanTree "1" *-- "0..*" HuffmanNode : owns via unique_ptr
    Compressor ..> HuffmanTree : builds codes
    Compressor ..> BitWriter : packs bits
    Compressor ..> FileUtils : reads frequencies
    Decompressor ..> HuffmanTree : rebuilds tree
    Decompressor ..> BitReader : unpacks bits
```

---

## Project Folder Structure

```text
ZipCore/
├── assets/
│   └── images/
│       ├── banner.svg
│       └── concept.svg
├── data/
│   ├── article.txt
│   ├── binary_sample.bin
│   ├── empty.txt
│   ├── records.csv
│   ├── repeated.txt
│   ├── sample.txt
│   └── single_symbol.txt
├── include/
│   ├── BitReader.hpp
│   ├── BitWriter.hpp
│   ├── Compressor.hpp
│   ├── Decompressor.hpp
│   ├── FileUtils.hpp
│   ├── HuffmanNode.hpp
│   └── HuffmanTree.hpp
├── output/
│   └── .gitkeep
├── src/
│   ├── BitReader.cpp
│   ├── BitWriter.cpp
│   ├── Compressor.cpp
│   ├── Decompressor.cpp
│   ├── FileUtils.cpp
│   ├── HuffmanTree.cpp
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

| File | Purpose | Key Classes / Functions |
| :--- | :--- | :--- |
| [`include/HuffmanNode.hpp`](include/HuffmanNode.hpp) | Binary tree node definition with smart-pointer ownership | `HuffmanNode` |
| [`include/HuffmanTree.hpp`](include/HuffmanTree.hpp) / [`src/HuffmanTree.cpp`](src/HuffmanTree.cpp) | Deterministic min-heap construction and prefix code generation | `HuffmanTree::build`, `validatePrefixFree` |
| [`include/BitWriter.hpp`](include/BitWriter.hpp) / [`src/BitWriter.cpp`](src/BitWriter.cpp) | MSB-first bit buffer flushing full bytes and returning tail padding | `BitWriter::writeBits`, `flush` |
| [`include/BitReader.hpp`](include/BitReader.hpp) / [`src/BitReader.cpp`](src/BitReader.cpp) | Stream bit extractor respecting exact `totalValidBits_` | `BitReader::readBit`, `hasMoreBits` |
| [`include/Compressor.hpp`](include/Compressor.hpp) / [`src/Compressor.cpp`](src/Compressor.cpp) | Two-pass encoder writing `.zcore` header, frequency table, and bits | `Compressor::compressFile` |
| [`include/Decompressor.hpp`](include/Decompressor.hpp) / [`src/Decompressor.cpp`](src/Decompressor.cpp) | Header validation, tree reconstruction, and bit-level decoding | `Decompressor::decompressFile` |
| [`include/FileUtils.hpp`](include/FileUtils.hpp) / [`src/FileUtils.cpp`](src/FileUtils.cpp) | Binary file reading, frequency counting, and byte-by-byte verification | `FileUtils::analyzeFrequencies`, `compareFilesByteByByte` |
| [`src/main.cpp`](src/main.cpp) | Interactive 7-option terminal interface and session stats | `main` |
| [`tests/test_main.cpp`](tests/test_main.cpp) | 10-case automated unit and round-trip verification suite | `main` (test runner) |

---

## Implemented Features

- Binary-mode byte frequency analysis for all values `0`–`255` with sorted frequency and percentage table.
- Deterministic Huffman tree construction with prefix-free validation.
- Single-symbol file support (`"0"` code) and empty-file support (`0` payload bytes).
- Bit-level `.zcore` compression and decompression using custom portable binary framing.
- Corrupt/truncated archive validation and automatic cleanup of failed partial output files.
- Overwrite protection preventing accidental in-place destruction of input files.
- Session statistics (header overhead, payload size, ratio, space saved, millisecond durations) and byte-by-byte verification.

---

## Algorithm Explanation

### 1. Frequency Analysis
Read the source file in 64 KB binary chunks (`std::ios::binary`) and increment `frequencies[static_cast<uint8_t>(byte)]`.

### 2. Huffman Tree Construction

```text
push leaf(sym, freq[sym]) for each sym with freq[sym] > 0 into min-heap
while heap.size() > 1:
    left  = heap.pop()
    right = heap.pop()
    parent = Node(left.freq + right.freq, min(left.minSym, right.minSym), left, right)
    heap.push(parent)
root = heap.pop()
```

### 3. Prefix Code Generation & Example Tree

Traverse recursively: append `'0'` on left edges, `'1'` on right edges. For example, given frequencies `'A': 50, 'B': 25, 'C': 15, 'D': 10`:

```mermaid
flowchart TD
    R["100"] -->|0| A["'A' (50) -> 0"]
    R -->|1| N50["50"]
    N50 -->|0| N25["25"]
    N50 -->|1| B["'B' (25) -> 11"]
    N25 -->|0| C["'C' (15) -> 100"]
    N25 -->|1| D["'D' (10) -> 101"]
```

- `'A'` (`50%`) receives `0` (1 bit)
- `'B'` (`25%`) receives `11` (2 bits)
- `'C'` (`15%`) receives `100` (3 bits)
- `'D'` (`10%`) receives `101` (3 bits)

No code is a prefix of any other code, allowing single-pass left-to-right bit decoding from root to leaf.

---

## Time and Space Complexity

Let $N$ be the input file size in bytes and $K \le 256$ be the number of unique byte symbols:

| Stage | Time Complexity | Space Complexity | Notes |
| :--- | :--- | :--- | :--- |
| **Frequency Analysis** | $O(N)$ | $O(1)$ (64 KB buffer + 256-entry array) | Single streaming pass |
| **Tree Construction** | $O(K \log K)$ | $O(K)$ | At most $2K - 1 \le 511$ nodes |
| **Compression Encoding** | $O(N \cdot L_{\text{avg}})$ | $O(K)$ | $L_{\text{avg}} \le K-1$ |
| **Decompression Decoding** | $O(N \cdot L_{\text{avg}})$ | $O(K)$ | Walks tree bit-by-bit |
| **Byte Verification** | $O(N)$ | $O(1)$ | Streaming 64 KB chunks |

---

## Prerequisites

- **G++** (GCC 6.3 or newer recommended) supporting C++17 (`-std=c++17`).
- Verify compiler installation:

```bash
g++ --version
```

---

## Installation and Setup

```bash
git clone https://github.com/jitacm/15-days-dev-c-cpp.git
cd 15-days-dev-c-cpp
cd ZipCore
```

If already at the repository root:

```bash
cd ZipCore
```

---

## Compilation and Execution

### Windows PowerShell

```powershell
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude src/main.cpp src/HuffmanTree.cpp src/Compressor.cpp src/Decompressor.cpp src/BitWriter.cpp src/BitReader.cpp src/FileUtils.cpp -o zipcore.exe
.\zipcore.exe
```

### Windows Command Prompt (CMD)

```cmd
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude src/main.cpp src/HuffmanTree.cpp src/Compressor.cpp src/Decompressor.cpp src/BitWriter.cpp src/BitReader.cpp src/FileUtils.cpp -o zipcore.exe
zipcore.exe
```

### Linux and macOS

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude src/main.cpp src/HuffmanTree.cpp src/Compressor.cpp src/Decompressor.cpp src/BitWriter.cpp src/BitReader.cpp src/FileUtils.cpp -o zipcore
./zipcore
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

1. Open `ZipCore/` in Visual Studio Code.
2. Install the **C/C++** extension if desired and select a C++17 `g++` compiler.
3. Open the integrated terminal (`Ctrl + \``) inside `ZipCore/`.
4. Compile and launch with the command above. Ensure `-Iinclude` is included so `include/*.hpp` headers resolve cleanly.

---

## How to Use

1. **Analyze File Frequencies:** Select a sample file or custom path to view byte counts and percentages sorted by descending frequency.
2. **Generate Huffman Codes:** Build the Huffman tree and inspect every symbol's prefix-free binary code and bit length.
3. **Compress File (.zcore):** Encode any text or binary file into a `.zcore` archive.
4. **Decompress File:** Validate a `.zcore` archive and reconstruct the exact original byte stream.
5. **Verify Restored File:** Compare two files byte-for-byte to confirm lossless restoration.
6. **View Compression Statistics:** Inspect detailed metrics from the most recent compression and decompression operations.
7. **Exit:** Confirm and exit safely.

---

## Sample Input and Output

Verified run compressing and restoring `data/article.txt`:

```text
+----------------------------------------------------------------------+
|                      LAST COMPRESSION SUMMARY                        |
+--------------------------------------+-------------------------------+
| Input File                           |              data/article.txt |
| Archive File                         |          output/article.zcore |
| Original File Size (bytes)           |                          1035 |
| Archive Header Size (bytes)          |                           421 |
| Compressed Payload Size (bytes)      |                           578 |
| Total Compressed Size (bytes)        |                           999 |
| Compression Ratio                    |                        0.9652 |
| Space Saved (%)                      |                         3.48% |
| Compression Duration (ms)            |                         5.237 |
+--------------------------------------+-------------------------------+

+----------------------------------------------------------------------+
|                     LAST DECOMPRESSION SUMMARY                       |
+--------------------------------------+-------------------------------+
| Archive File                         |          output/article.zcore |
| Restored File                        |   output/restored_article.txt |
| Archive Size (bytes)                 |                           999 |
| Restored Size (bytes)                |                          1035 |
| Decompression Duration (ms)          |                         1.648 |
+--------------------------------------+-------------------------------+

  Verification      : [MATCH] Files are 100% byte-for-byte identical (1035 bytes).
```

---

## Sample Data Documentation

| File | Description | Compression Behavior |
| :--- | :--- | :--- |
| [`data/sample.txt`](data/sample.txt) | Short 3-line utility overview | Demonstrates code generation; header overhead outweighs small input savings |
| [`data/repeated.txt`](data/repeated.txt) | Highly repetitive `A..D` block patterns | Achieves strong compression using 2–3 bit codes |
| [`data/article.txt`](data/article.txt) | 1,035-byte technical prose | Compresses cleanly below original size (`999` bytes including header) |
| [`data/records.csv`](data/records.csv) | Tabular inventory records | Tests skewed CSV token frequencies |
| [`data/empty.txt`](data/empty.txt) | 0-byte file | Produces valid 16-byte header-only `.zcore` archive |
| [`data/single_symbol.txt`](data/single_symbol.txt) | 200 repeated `'A'` bytes | Tests single-symbol `"0"` code path |
| [`data/binary_sample.bin`](data/binary_sample.bin) | 512-byte binary fixture (`0x00`, `0xFF`, structured bytes) | Verifies binary-safe non-ASCII processing |

---

## Memory Management

- `HuffmanNode` hierarchies are owned exclusively by `std::unique_ptr<HuffmanNode>`, preventing leaks when trees are rebuilt or exceptions occur.
- File streaming uses bounded 64 KB `std::vector<char>` chunks so arbitrarily large files never cause unbounded RAM allocation.
- `Decompressor` checks `uniqueSymbols <= 256` and `archiveSize >= expectedHeaderSize` before allocating or traversing structures.

---

## Error Handling

- Missing/unreadable files throw `std::runtime_error` and display clear error messages without crashing the CLI.
- Same-path input/output operations are rejected to preserve source files.
- Corrupt magic bytes, unsupported versions, invalid padding (`> 7`), duplicate symbols, mismatched frequency sums, truncated payloads, and unexpected trailing bits are rejected with cleanup of partial outputs.

---

## Testing Instructions

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude tests/test_main.cpp src/HuffmanTree.cpp src/Compressor.cpp src/Decompressor.cpp src/BitWriter.cpp src/BitReader.cpp src/FileUtils.cpp -o zipcore_tests
./zipcore_tests
```

*(On Windows PowerShell: `.\zipcore_tests.exe`)*

| Test ID | Test Scenario | Input | Expected Output | Verification Method |
| :--- | :--- | :--- | :--- | :--- |
| ZC-01 | Empty file compression | 0-byte file | 16-byte `.zcore`, restores to 0 bytes | `test_empty_file_compression` |
| ZC-02 | Single-symbol file | 150 `'Z'` bytes | `uniqueSymbols == 1`, exact 150-byte restore | `test_single_symbol_file` |
| ZC-03 | Normal text compression | `data/article.txt` | Compressed smaller; identical restore | `test_normal_text_compression` |
| ZC-04 | Binary file restoration | `0x00..0xFF` bytes | 100% byte-identical restore | `test_binary_file_restoration` |
| ZC-05 | Frequency accuracy | 7-byte mixed fixture | Exact counts per byte value | `test_frequency_table_accuracy` |
| ZC-06 | Huffman tree correctness | Skewed counts `50,25,10,5` | Monotonic code lengths | `test_huffman_tree_correctness` |
| ZC-07 | Prefix-free validation | `data/sample.txt` | `validatePrefixFree() == true` | `test_prefix_free_code_validation` |
| ZC-08 | Corrupted archive rejection | Bad magic header | Throws exception, cleans partial output | `test_corrupted_archive_rejection` |
| ZC-09 | Truncated archive rejection | Payload trimmed by 5 bytes | Throws exception, cleans partial output | `test_truncated_archive_rejection` |
| ZC-10 | Multi-dataset round-trip | 5 sample datasets | All match byte-for-byte | `test_byte_for_byte_round_trip_datasets` |

---

## Troubleshooting

- **`g++` not recognized:** Install MinGW-w64 / GCC (Windows), `g++` (Linux), or Xcode CLI tools (macOS) and add it to `PATH`.
- **Missing header errors:** Confirm `-Iinclude` is passed and run from `ZipCore/`.
- **Why did a tiny file grow slightly?** `.zcore` stores a 16-byte header plus `9` bytes per unique symbol. For tiny files with high symbol diversity, header metadata exceeds bit savings; on larger or repetitive inputs, savings rapidly overtake header overhead.

---

## Frequently Asked Questions

**Q: Can `.zcore` files be opened with WinRAR, 7-Zip, or `unzip`?**  
No. `.zcore` is ZipCore's own documented binary format created specifically to demonstrate static Huffman coding and portable binary framing.

**Q: Does ZipCore modify or delete my original file?**  
Never. Source paths are opened read-only and same-path destination writes are blocked.

---

## Contributing

Please read [CONTRIBUTING.md](CONTRIBUTING.md) before submitting a pull request.

---

## Learning Resources

- [cppreference C++ Reference](https://en.cppreference.com/w/cpp)
- [GCC C++ Standards Support](https://gcc.gnu.org/projects/cxx-status.html)
- [David A. Huffman (1952) — A Method for the Construction of Minimum-Redundancy Codes](https://compression.ru/download/articles/huff/huffman_1952_minimum-redundancy-codes.pdf)

---

## Acknowledgements

- **JIT ACM Student Chapter**
- **15 Days Dev Challenge 2026**
- **C/C++ Development Domain**
