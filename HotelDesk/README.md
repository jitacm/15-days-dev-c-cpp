![HotelDesk banner](assets/banner.svg)

# HotelDesk — Hotel Management System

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

Hotel staff need to know whether a room can be assigned and what to charge when its guest leaves. HotelDesk pairs each of ten rooms with its current guest. Staff can check vacancies, enter a stay and settle it in the same session.

## Problem Statement

A separate guest list and vacancy sheet can disagree. Keeping the guest inside the room lets both the vacancy view and checkout read the same record.

## Project Objectives

- Prevent double bookings.
- Register guests with a validated contact.
- Quote the bill before releasing the room.

## Real-World Applications

Reception training, guesthouse check-in exercises and demonstrations of fixed inventory.

## Learning Outcomes

Follow a pointer to a room in an array. Learn how building a local customer first keeps partial input out of the register.

## Technology Stack

| Technology | Purpose | Use in HotelDesk |
|---|---|---|
| C11 | Program structure | hotel module and the menu |
| stdio and stdlib | Text input | fgets and strtol check complete responses |
| Fixed arrays | Data management | Prevent double bookings |
| gcc and optional Make | Build | Compile the three translation units together |

## Programming Concepts

A pointer lets the booking routine update the selected array element. Assigning a structure copies the validated customer into the room.

```c
r->guest = guest;
```

The number helper uses strtol and rejects trailing characters. Zero signals the end of input because all valid choices are positive.

## System Architecture

initialHotel sets up ten rooms. selectRoom passes the matching room to book or checkout. The rooms and bookings views read that same Hotel object.

## Application Workflow

```mermaid
flowchart TD
    A["Room selection"] --> B{"Room free?"}
    B -->|No| X["Return to menu"]
    B -->|Yes| C["Validate guest"]
    C --> D["Commit booking"]
    D --> E["Quote at checkout"]
    E --> F{"Confirmed?"}
    F -->|Yes| G["Release room"]
    F -->|No| H["Keep booking"]
    
```

## Data Structures

| Type and field | Data type | Role | Example |
|---|---|---|---|
| `Room.number` | `int` | `Room identifier` | `101` |
| `Room.type` | `char[16]` | `Rate category` | `Standard` |
| `Room.rate` | `int` | `INR per night` | `1500` |
| `Room.guest` | `Customer` | `Current occupant` | `ID 7` |
| `Customer.id` | `int` | `Zero means free` | `7` |
| `Customer.name` | `char[51]` | `Guest name` | `Riya Sen` |
| `Customer.contact` | `char[16]` | `Digits including leading zeroes` | `0000000001` |
| `Customer.nights` | `int` | `Stay length` | `3` |
| `Hotel.rooms` | `Room[10]` | `Room inventory` | `101 to 110` |

## Project Folder Structure

- **include/** — hotel.h, utils.h
- **src/** — main.c, hotel.c, utils.c
- **data/** — guests.txt
- **assets/** — banner.svg
- **tests/** — TEST_CASES.md
- **Project root** — README.md, CONTRIBUTING.md, Makefile and .gitignore

## File-by-File Explanation

| File | Responsibility |
|---|---|
| [src/main.c](src/main.c) | Welcome screen, choice dispatch and session exit. |
| [src/hotel.c](src/hotel.c) | initialHotel sets up ten rooms. selectRoom passes the matching room to book or checkout. The rooms and bookings views read that same Hotel object. |
| [include/hotel.h](include/hotel.h) | Types and public operations for hotel. |
| [include/utils.h](include/utils.h) | Declarations for shared input functions. |
| [src/utils.c](src/utils.c) | Line reading, numeric limits and yes/no confirmation. |
| [data/guests.txt](data/guests.txt) | Pipe-separated practice stays with a header. Enter them manually. Room rates come from initialHotel. Guest data disappears on exit. |
| [assets/banner.svg](assets/banner.svg) | Local vector artwork for this guide. |
| [tests/TEST_CASES.md](tests/TEST_CASES.md) | Reproducible terminal sessions and verification status. |
| [Makefile](Makefile) | Build target and header dependencies. |
| [.gitignore](.gitignore) | Local compiler and editor artifacts. |
| [README.md](README.md) | Build guide and worked example. |
| [CONTRIBUTING.md](CONTRIBUTING.md) | Proposals, review workflow and issue templates. |

## Existing Features

| Menu | Action | Behavior |
|---|---|---|
| 1 | View All Rooms | Show rates and occupancy |
| 2 | View Available Rooms | Skip occupied rooms |
| 3 | Book a Room | Enter room, customer ID, name, contact and nights |
| 4 | View Current Bookings | List guest IDs by room |
| 5 | Customer Checkout | Enter room, review charge and confirm |
| 6 | Exit | End the session |

## Installation Guide

Run from the project directory with a C11 compiler. On Windows use MinGW-w64 with its bin directory on PATH. On Linux install GCC and G++ from your distribution. On macOS install the Command Line Tools with `xcode-select --install`. With Clang, substitute `clang` for `gcc`. 

Install Git for cloning. From a terminal, use the following commands. If you already have the repository, navigate to the same folder.

```sh
git clone https://github.com/jitacm/15-days-dev-c-cpp.git
cd 15-days-dev-c-cpp/HotelDesk
gcc --version
```

## Compilation Instructions

Compile directly from the folder containing the Makefile.

```sh
gcc -std=c11 -Wall -Wextra -Wpedantic -Iinclude src/main.c src/hotel.c src/utils.c -o hoteldesk
```

Alternatively, run `make` or `mingw32-make` on Windows with MinGW Make. Force a rebuild with `make -B`. To use Clang with Make, run `make -B CC=clang`.

**Windows PowerShell**

```powershell
.\hoteldesk.exe
```

**Linux and macOS**

```sh
./hoteldesk
```

## How to Use

Start with 2. For 3, use room 101, ID 7, Riya Sen, 0000000001 and 3 nights. Verify the booking with 4. Choose 5 and 101, then y to release it. With 1 verify the room is available again.

Press Enter after each input. Confirm with y or Y. Other responses decline the action.

## Sample Input and Output

Enter these values in sequence. The captured output omits repeated menus and the closing message. Piped input leaves adjacent prompts on the same line.

```text
3 → 101 → 7 → Riya Sen → 0000000001 → 3 → 5 → 101 → y → 2 → 6
```

```text
Room number: Customer ID: Guest name: Contact (7-15 digits): Nights: Booked room 101 for Riya Sen.
Room number: Riya Sen | INR 1500 x 3 nights | Total INR 4500
Confirm checkout [y/N]: Checkout complete. Room available.
Room  Category     INR/night  Status
101   Standard          1500  Available
102   Standard          1500  Available
103   Standard          1500  Available
104   Standard          1500  Available
105   Deluxe            2500  Available
106   Deluxe            2500  Available
107   Deluxe            2500  Available
108   Deluxe            2500  Available
109   Suite             3500  Available
110   Suite             3500  Available
```

**Invalid input example** in a fresh session. Enter `3 → 101 → 7 → Riya Sen → 0000000001 → 3 → 3 → 101 → 6`. The program reports the following message.

```text
Room occupied.
```

## Algorithms and Business Logic

Rooms 101–104 cost INR 1500, 105–108 cost INR 2500 and 109–110 cost INR 3500 per night. Total = rate × nights. Three nights at 1500 cost INR 4500. Declining the bill leaves the guest in place.

## Time and Space Complexity

For R rooms, listing, checking ID uniqueness and locating a room each take O(R) time. Clearing a known room takes O(1). Storage is O(R) with O(1) temporary space.

## Sample Data

[data/guests.txt](data/guests.txt) — Pipe-separated practice stays with a header. Enter them manually. Room rates come from initialHotel. Guest data disappears on exit.

```text
Room|Customer ID|Name|Contact|Nights
101|7|Riya Sen|0000000001|3
109|8|Dev Roy|0000000002|2
```

## Error Handling

IDs range from 1 to 999999. Contacts need 7–15 digits and stays need 1–365 nights. Unknown rooms and occupied rooms return to the menu. No files are read at startup.

Interrupted registration never commits a partial guest.

## Testing Instructions

Build with warnings enabled. Replay the walkthrough and compare with the captured output. Restart for each row in [the manual test plan](tests/TEST_CASES.md). Use a disposable copy for file changes.

The recorded Linux runs cover 17 scenarios. Address and undefined-behavior checks ran with leak detection disabled. Windows and macOS runs remain unverified.

## Contribution Opportunities

The [contribution guide](CONTRIBUTING.md) describes 25 proposals with acceptance checks. Examples by area include the following.

- **Core functionality** — Filter by category.
- **Algorithms** — Filter by budget.
- **Data structures** — Maintenance status.
- **File handling** — Printable invoice.
- **Testing** — Exercise the capacity boundary.
- **Performance optimization** — Index room lookup.
- **Documentation** — Explain desk handovers.

## Future Enhancements

Date-aware reservations could build on room maintenance states. A revenue journal could later support monthly reports.

## Known Limitations

One room per active customer ID. The bill excludes services and taxes. No calendar or saved stays.

## Troubleshooting

| Symptom | Check |
|---|---|
| Compiler missing or wrong standard | Run `gcc --version` and check PATH. Keep `-std=c11`. |
| Header missing or unresolved symbol | Build in HotelDesk with `-Iinclude` and all three source files. |
| Sample path missing | Verify [data/guests.txt](data/guests.txt) relative to the project folder. Pipe-separated practice stays with a header. |
| Permission denied | Build in a writable directory and check executable permissions. Use writable copies for file tests. |
| Input rejected | IDs range from 1 to 999999. Contacts need 7–15 digits and stays need 1–365 nights. Unknown rooms and occupied rooms return to the menu. No files are read at startup. |

## Frequently Asked Questions

**Why does a room stay occupied?**

Checkout releases it only after y or Y. A declined quote preserves the guest.

**Can a contact start with zero?**

Yes. It is stored as text so leading zeros survive.

## Contributing

See [CONTRIBUTING.md](CONTRIBUTING.md) for setup, issue templates and review guidance. Original proposals and contributions across projects are welcome. Your pull request serves as your submission.

## Learning Resources

- [C standard library reference](https://en.cppreference.com/w/c)
- [Struct declarations](https://en.cppreference.com/w/c/language/struct)
- [Open Data Structures](https://opendatastructures.org/) for array operations and search costs
- [OpenDSA](https://opendsa.org/) for algorithm exercises

## Acknowledgements

JIT ACM Student Chapter · 15 Days Dev Challenge 2026. Thanks to the maintainers of cppreference and Open Data Structures for their public learning materials.

