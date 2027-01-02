<div align="center">

![PixelLab Banner](assets/images/banner.svg)

# PixelLab

**Digital Image Processing & Pixel Transformation Utility**

![Language](https://img.shields.io/badge/Language-C-00599C?style=for-the-badge&logo=c&logoColor=white)
![Standard](https://img.shields.io/badge/Standard-C11-4F46E5?style=for-the-badge)
![Difficulty](https://img.shields.io/badge/Difficulty-Intermediate-14B8A6?style=for-the-badge)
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

**PixelLab** is a pure C11 image processing console laboratory that parses, manipulates, filters, transforms, and exports uncompressed 24-bit **BMP** and binary **PPM P6** raster images without any external image libraries. Every operation works directly over dynamically allocated RGB pixel buffers using explicit binary file I/O and integer/floating-point matrix math.

- **Intended Users:** C programmers and computer graphics students exploring raster representation, binary file headers, pixel shaders, and convolution kernels.
- **Core Functionality:** Format-independent pixel loading/saving (24-bit BMP and PPM P6), luminance grayscale, color negative, clamped brightness adjustment, horizontal/vertical flips, 90°/180°/270° matrix rotations, 3×3 box blur, and one-step restoration to the original image.

![PixelLab RGB Pixels and Convolution Concept](assets/images/concept.png)

---

## Problem Statement

Modern graphics toolkits often hide how raster images are stored on disk and transformed in memory. Building reliable image software in C requires solving real systems challenges manually:

- Decoding binary file headers without unsafe compiler struct-packing assumptions.
- Handling 24-bit BMP bottom-up row storage, `BGR` byte ordering, and 4-byte row-stride padding.
- Validating image dimensions against `SIZE_MAX` multiplication overflow before `malloc()`/`calloc()`.
- Performing non-destructive spatial neighborhood convolutions (box blur) and non-square coordinate remapping (90°/270° rotations) cleanly.

---

## Project Objectives

1. **Portable Binary Image Parsing:** Implement explicit byte-level 24-bit BMP and PPM P6 decoders and encoders.
2. **In-Memory Pixel Abstraction:** Store loaded images uniformly as `width * height` RGB `Pixel` arrays with bounds-checked accessors.
3. **Point & Spatial Image Filters:** Implement luminance grayscale, negative, clamped brightness, and a double-buffered 3×3 box blur.
4. **Geometric Matrix Transformations:** Support flips and 90°/180°/270° rotations including non-square dimension updates.
5. **Non-Destructive Workflow:** Keep an original clone in memory for instant restoration and guard against accidental source-file overwrites.

---

## Real-World Applications

- **Embedded Camera & Display Pipelines:** Firmware raster preprocessing, sensor rotation, and color conversion without heavyweight SDKs.
- **Computer Vision Preprocessing:** Normalization, grayscale luminance reduction, and noise-smoothing kernels.
- **Graphics Tooling & Batch Converters:** Format transcoding between raw raster streams and desktop bitmap formats.

> **Educational vs. Production Distinction:** PixelLab supports uncompressed 24-bit BMP and 8-bit-per-channel PPM P6 images in memory. Production imaging engines additionally handle compressed codecs (PNG/JPEG/WebP), ICC color profiles, SIMD vectorization, and tiled out-of-core processing.

---

## Learning Outcomes

- Explicit little-endian binary decoding/encoding without `#pragma pack`.
- Safe 2D-to-1D row-major indexing (`y * width + x`) and overflow-guarded dynamic allocation.
- Double buffering in spatial convolution filters to avoid feedback corruption.
- Matrix coordinate mapping for arbitrary rectangular rotations.

---

## Technology Stack

| Component | Specification |
| :--- | :--- |
| **Language** | C (ISO C11) |
| **Compiler** | GCC (`gcc -std=c11 -Wall -Wextra -Wpedantic`) |
| **Standard Libraries** | `stdio.h`, `stdlib.h`, `string.h`, `stdint.h`, `stdbool.h`, `ctype.h`, `errno.h`, `limits.h` |
| **Supported Formats** | 24-bit uncompressed BMP (`BI_RGB`), binary PPM (`P6`, maxval `255`) |
| **Supported Platforms** | Windows (PowerShell / CMD), Linux, macOS |

---

## Core Programming Concepts

| Concept | Implementation | Source |
| :--- | :--- | :--- |
| **Overflow-Guarded Allocation** | Checks `w > SIZE_MAX / h` and `count > SIZE_MAX / sizeof(Pixel)` | [`src/image.c`](src/image.c) (`img_allocate`) |
| **Portable BMP Stride & Padding** | Computes `row_stride = ((width * 3 + 3) / 4) * 4` and handles `BGR` order | [`src/bmp.c`](src/bmp.c) (`bmp_load`, `bmp_save`) |
| **Comment-Aware PPM Parser** | Skips whitespace and `#` comment lines before reading raw RGB stream | [`src/ppm.c`](src/ppm.c) (`ppm_load`) |
| **Double-Buffered Convolution** | Allocates separate output `Image` during 3×3 blur with border neighbor clamping | [`src/filters.c`](src/filters.c) (`filter_box_blur`) |
| **Rectangular Matrix Rotation** | Maps `(x, y)` to `(h - 1 - y, x)` (90° CW) and swaps `width`/`height` | [`src/transform.c`](src/transform.c) (`transform_rotate_90_cw`) |

---

## System Architecture

```mermaid
flowchart TB
    CLI["CLI Controller (src/main.c)"] --> Utils["Input & Path Guards (src/utils.c)"]
    CLI --> BMP["BMP Codec (src/bmp.c)"]
    CLI --> PPM["PPM P6 Codec (src/ppm.c)"]
    CLI --> Filters["Pixel Filters (src/filters.c)"]
    CLI --> Trans["Geometric Transforms (src/transform.c)"]
    BMP --> Img["Image Buffer Core (src/image.c)"]
    PPM --> Img
    Filters --> Img
    Trans --> Img
```

---

## Application Workflow

```mermaid
flowchart TD
    Start(["Launch PixelLab"]) --> Menu["Display Menu (1-11)"]
    Menu --> Choice{"Option"}
    Choice -->|1| Load["Load .bmp or .ppm & Clone Original"]
    Choice -->|2| Info["View Dimensions, Format & Buffer Size"]
    Choice -->|3| Gray["Convert to Luminance Grayscale"]
    Choice -->|4| Neg["Invert RGB Channels"]
    Choice -->|5| Bright["Clamp Brightness (-255..+255)"]
    Choice -->|6| Flip["Flip Horizontal or Vertical"]
    Choice -->|7| Rot["Rotate 90 / 180 / 270 CW"]
    Choice -->|8| Blur["Apply 3x3 Box Blur"]
    Choice -->|9| Save["Export as PPM P6 or 24-bit BMP"]
    Choice -->|10| Rest["Restore Original Clone"]
    Choice -->|11| Exit{"Confirm Exit?"}
    Load --> Menu
    Info --> Menu
    Gray --> Menu
    Neg --> Menu
    Bright --> Menu
    Flip --> Menu
    Rot --> Menu
    Blur --> Menu
    Save --> Menu
    Rest --> Menu
    Exit -->|No| Menu
    Exit -->|Yes| Done(["Free Buffers & Exit"])
```

---

## Data Structure Explanation

- **`Pixel`:** `{ uint8_t r, g, b; }` representing 24-bit sRGB channel intensities (`0..255`).
- **`Image`:** Stores `width`, `height`, `format` (`IMG_FMT_PPM_P6` or `IMG_FMT_BMP_24`), and a contiguous row-major `Pixel *pixels` buffer.
- **`PixelLabState`:** Holds both `current` (active working image) and `original` (immutable clone created at load time) for instant rollback.

---

## Structure Relationship Diagram

```mermaid
classDiagram
    class PixelLabState {
        +Image current
        +Image original
        +char[256] source_path
        +uint32_t orig_width
        +uint32_t orig_height
        +ImageFormat orig_format
    }
    class Image {
        +uint32_t width
        +uint32_t height
        +ImageFormat format
        +Pixel* pixels
    }
    class Pixel {
        +uint8_t r
        +uint8_t g
        +uint8_t b
    }

    PixelLabState "1" *-- "2" Image : holds current & original
    Image "1" *-- "1..*" Pixel : contiguous row-major buffer
```

---

## Project Folder Structure

```text
PixelLab/
├── assets/
│   └── images/
│       ├── banner.svg
│       └── concept.png
├── data/
│   ├── architecture.bmp
│   ├── color_grid.ppm
│   ├── landscape.bmp
│   └── nature.ppm
├── docs/
│   ├── preview_after.png
│   └── preview_before.png
├── include/
│   ├── bmp.h
│   ├── filters.h
│   ├── image.h
│   ├── ppm.h
│   ├── transform.h
│   └── utils.h
├── output/
│   └── .gitkeep
├── src/
│   ├── bmp.c
│   ├── filters.c
│   ├── image.c
│   ├── main.c
│   ├── ppm.c
│   ├── transform.c
│   └── utils.c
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
| [`include/image.h`](include/image.h) / [`src/image.c`](src/image.c) | Pixel & Image models, overflow-safe alloc, bounds-checked accessors | `Pixel`, `Image`, `img_allocate`, `img_clone`, `img_get_pixel` |
| [`include/bmp.h`](include/bmp.h) / [`src/bmp.c`](src/bmp.c) | 24-bit uncompressed BMP decoder/encoder with row padding | `bmp_load`, `bmp_save` |
| [`include/ppm.h`](include/ppm.h) / [`src/ppm.c`](src/ppm.c) | Binary PPM P6 (`maxval=255`) parser and writer | `ppm_load`, `ppm_save` |
| [`include/filters.h`](include/filters.h) / [`src/filters.c`](src/filters.c) | Grayscale, negative, clamped brightness, 3×3 box blur | `filter_grayscale`, `filter_negative`, `filter_brightness`, `filter_box_blur` |
| [`include/transform.h`](include/transform.h) / [`src/transform.c`](src/transform.c) | Horizontal/vertical flips and 90°/180°/270° rotations | `transform_flip_horizontal`, `transform_rotate_90_cw` |
| [`include/utils.h`](include/utils.h) / [`src/utils.c`](src/utils.c) | Safe console input, integer parsing, path comparison | `pl_prompt_int`, `pl_paths_equal` |
| [`src/main.c`](src/main.c) | 11-option interactive studio loop | `main` |
| [`tests/test_main.c`](tests/test_main.c) | 10-case automated verification suite | `main` (test runner) |

---

## Implemented Features

- Load and export 24-bit uncompressed BMP (with 4-byte row padding and bottom-up/top-down support) and binary PPM P6 (`255`).
- Image metadata inspector (original vs. current dimensions, pixel count, RGB buffer size).
- Luminance grayscale (`0.299R + 0.587G + 0.114B`), RGB negative, and clamped brightness (`-255..+255`).
- Horizontal and vertical flips; 90°, 180°, and 270° clockwise rotations with dimension swapping.
- Double-buffered 3×3 box blur with valid-neighbor border clamping.
- Original image restoration and overwrite confirmation prompts.

---

## Algorithm Explanation

### 1. Luminance Grayscale
$$\text{Gray} = \text{clamp}(\lfloor 0.299R + 0.587G + 0.114B + 0.5 \rfloor, 0, 255)$$

### 2. Matrix Rotation (90° Clockwise)
For an image of width $W$ and height $H$, rotated dimensions become $W' = H$, $H' = W$:
$$(x', y') = (H - 1 - y, x)$$
For example, in a $3 \times 2$ image ($W=3, H=2$), corner $(0, 0)$ maps to $(1, 0)$ and $(2, 1)$ maps to $(0, 2)$ in the resulting $2 \times 3$ image.

### 3. 3×3 Box Blur & Border Handling
Each output pixel $(x, y)$ averages only coordinates $(n_x, n_y)$ falling inside $[0, W-1] \times [0, H-1]$. Interior pixels average 9 neighbors, edge pixels average 6, and corner pixels average 4—preventing artificial black vignette borders.

---

## Time and Space Complexity

Let $W$ be image width, $H$ be height, and $P = W \cdot H$ be total pixel count:

| Operation | Time Complexity | Extra Space | Notes |
| :--- | :--- | :--- | :--- |
| **Grayscale / Negative / Brightness** | $O(P)$ | $O(1)$ | In-place single pass |
| **Horizontal / Vertical Flip** | $O(P)$ | $O(1)$ | In-place symmetric swaps |
| **90° / 180° / 270° Rotation** | $O(P)$ | $O(P)$ | Allocates destination buffer |
| **3×3 Box Blur** | $O(P)$ | $O(P)$ | Separate output buffer prevents feedback |
| **BMP / PPM Load & Save** | $O(P)$ | $O(W)$ (BMP) / $O(P)$ (PPM) | Row-by-row vs contiguous RGB array |

---

## Prerequisites

- **GCC** (version 6.3 or newer) with C11 support.
- Verify compiler installation: `gcc --version`.

---

## Installation and Setup

```bash
git clone https://github.com/jitacm/15-days-dev-c-cpp.git
cd 15-days-dev-c-cpp
cd PixelLab
```

If already at the repository root:

```bash
cd PixelLab
```

---

## Compilation and Execution

### Windows PowerShell

```powershell
gcc -std=c11 -Wall -Wextra -Wpedantic -Iinclude src/main.c src/image.c src/bmp.c src/ppm.c src/filters.c src/transform.c src/utils.c -o pixellab.exe
.\pixellab.exe
```

### Windows Command Prompt (CMD)

```cmd
gcc -std=c11 -Wall -Wextra -Wpedantic -Iinclude src/main.c src/image.c src/bmp.c src/ppm.c src/filters.c src/transform.c src/utils.c -o pixellab.exe
pixellab.exe
```

### Linux and macOS

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic -Iinclude src/main.c src/image.c src/bmp.c src/ppm.c src/filters.c src/transform.c src/utils.c -o pixellab
./pixellab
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

1. Open `PixelLab/` in Visual Studio Code.
2. Open the integrated terminal (`Ctrl + \``).
3. Run the compilation command from `PixelLab/` with `-Iinclude` so headers and `data/` sample paths resolve.

---

## How to Use

1. Load a sample image (`1–4`) or enter a custom `.bmp`/`.ppm` path (`5`).
2. Inspect dimensions and RGB buffer size with option `2`.
3. Chain filters (`3–5`, `8`) and geometric transforms (`6–7`).
4. Export via option `9` as PPM P6 or 24-bit BMP, or revert anytime with option `10`.

---

## Sample Input and Output

Verified run loading `data/landscape.bmp` (`165 x 110 px`), rotating 90° clockwise (`110 x 165 px`), applying 3×3 box blur, and saving to BMP:

```text
  [OK] Loaded 'data/landscape.bmp' (165 x 110 px, BMP (24-bit Uncompressed)).
  [OK] Rotated image. Current dimensions: 110 x 165 px.
  [OK] Applied 3x3 box blur filter.

+----------------------------------------------------------------------+
|                          IMAGE INFORMATION                           |
+--------------------------------------+-------------------------------+
| Source Path                          | data/landscape.bmp            |
| File Format                          | BMP (24-bit Uncompressed)     |
| Original Width                       |                        165 px |
| Original Height                      |                        110 px |
| Current Width                        |                        110 px |
| Current Height                       |                        165 px |
| Total Pixels                         |                         18150 |
| Pixel Buffer Size (RGB)              |                   54450 bytes |
+--------------------------------------+-------------------------------+

  [OK] Saved 110 x 165 px image to 'output/landscape_transformed.bmp'.
  [OK] Restored original image (165 x 110 px).
```

**Actual Program Output Preview (`data/landscape.bmp` -> Rotate 90° CW + 3×3 Box Blur):**

| Original (`165 × 110 px`) | Transformed (`110 × 165 px`) |
| :---: | :---: |
| ![Before](docs/preview_before.png) | ![After](docs/preview_after.png) |

---

## Sample Data Documentation

| File | Format | Dimensions | Details |
| :--- | :--- | :--- | :--- |
| [`data/landscape.bmp`](data/landscape.bmp) | 24-bit BMP | `165 × 110` | Non-square sunset mountain & lake scene; `165 × 3 = 495` bytes/row + `1` padding byte |
| [`data/architecture.bmp`](data/architecture.bmp) | 24-bit BMP | `150 × 120` | Geometric illuminated city skyline; `150 × 3 = 450` bytes/row + `2` padding bytes |
| [`data/nature.ppm`](data/nature.ppm) | PPM P6 | `160 × 120` | Rolling hills and tree silhouette in binary RGB |
| [`data/color_grid.ppm`](data/color_grid.ppm) | PPM P6 | `128 × 96` | Programmatically generated primary/secondary color blocks & gradient ramp |

---

## Memory Management

- `img_allocate()` validates dimension limits and checks multiplication overflow before `calloc()`.
- `filters.c` and `transform.c` swap buffer pointers cleanly and free the previous pixel array only after the replacement allocation succeeds.
- On exit, `main()` frees both `state.current` and `state.original`.

---

## Error Handling

- Rejects non-`BM` headers, compressed/non-24-bit BMPs, non-`P6` or non-`255` PPM files, truncated files, and out-of-range dimensions.
- Prompts before overwriting existing files or the loaded source image.

---

## Testing Instructions

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic -Iinclude tests/test_main.c src/image.c src/bmp.c src/ppm.c src/filters.c src/transform.c -o pixellab_tests
./pixellab_tests
```

*(On Windows PowerShell: `.\pixellab_tests.exe`)*

| Test ID | Scenario | Expected Output | Verification |
| :--- | :--- | :--- | :--- |
| PL-01 | BMP loading | `165x110` padded BMP loads accurately | `test_bmp_loading` |
| PL-02 | PPM loading | `128x96` P6 PPM loads accurately | `test_ppm_loading` |
| PL-03 | Grayscale | Luminance values `141` and `76` | `test_grayscale_conversion` |
| PL-04 | Negative | Channels inverted (`255 - c`) | `test_negative_transformation` |
| PL-05 | Brightness clamping | Saturates cleanly at `255` and `0` | `test_brightness_clamping` |
| PL-06 | Horizontal flip | Row pixels reversed | `test_horizontal_flipping` |
| PL-07 | Non-square rotation | `3x2` -> `2x3` -> `3x2` exact pixel mapping | `test_non_square_image_rotation` |
| PL-08 | Box blur | Center `10,20,3`, corner `23,45,7` | `test_blur_filtering` |
| PL-09 | Malformed rejection | Bad BMP and ASCII P3 rejected | `test_malformed_image_rejection` |
| PL-10 | Save & reload | 5×3 padded BMP and PPM match pixel-for-pixel | `test_save_and_reload_pixel_comparison` |

---

## Troubleshooting

- **`Only uncompressed 24-bit RGB BMP files are supported`:** Export BMPs without compression or alpha channel (`24-bit RGB`).
- **Missing sample images:** Run the binary from inside `PixelLab/` so `data/` resolves correctly.

---

## Frequently Asked Questions

**Q: Can I open a `.bmp` image and save it as `.ppm` (or vice versa)?**  
Yes. Once loaded into the unified `Pixel` buffer, option `9` can export in either PPM P6 or 24-bit BMP format.

**Q: Why does a `165`-pixel-wide BMP have row padding?**  
The BMP specification requires every scanline to be padded to a multiple of 4 bytes. `165 × 3 = 495` bytes, so 1 zero-padding byte is appended per row to reach `496` bytes.

---

## Contributing

Please read [CONTRIBUTING.md](CONTRIBUTING.md) before submitting a pull request.

---

## Learning Resources

- [cppreference C Reference](https://en.cppreference.com/w/c)
- [Netpbm PPM Format Specification](https://netpbm.sourceforge.net/doc/ppm.html)
- [Microsoft Windows BMP File Format Reference](https://learn.microsoft.com/en-us/windows/win32/gdi/bitmap-storage)

---

## Acknowledgements

- **JIT ACM Student Chapter**
- **15 Days Dev Challenge 2026**
- **C/C++ Development Domain**
