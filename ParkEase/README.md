# ParkEase – Digital Parking Management System

## Project Overview

ParkEase is a C99 console application for managing a small parking lot. It is part of the JIT ACM 15 Days Dev Challenge 2026. An operator can check in a car or bike, see who occupies each slot and release a slot at checkout.

**Records are held temporarily in memory. All records are cleared when the program terminates.**

## Problem Statement

A paper register can show an old entry after a vehicle leaves. An operator might then turn away a driver despite having space, or assign the same slot twice. ParkEase uses one record per slot so the vehicle list and availability counts reflect the same information.

## Project Objectives

- Let an operator choose a free slot while preventing duplicate entries.
- Release the correct slot using the vehicle registration number.
- Keep the code approachable for contributors learning C.

## Existing Features

| Menu choice | What happens |
| --- | --- |
| 1. Vehicle Entry | Records the registration, owner, type and selected slot. Rejects duplicates and blocks entry when full. |
| 2. Vehicle Exit | Finds a parked vehicle and releases its slot. An unknown registration leaves the lot unchanged. |
| 3. Display Parked Vehicles | Lists occupied slots in slot order or reports an empty lot. |
| 4. Check Parking Availability | Shows total, occupied and free slots. |
| 5. Exit Application | Ends the session and clears its records. |

## Technology Stack

C99, GCC and the standard C libraries for input, strings, character handling and numeric conversion. No external dependencies are required.

## Programming Concepts Used

- A fixed array holds 20 `Vehicle` structures. Slot 1 maps to array index 0.
- Loops and conditions locate registrations and count occupied slots.
- Functions share the array through parameters. Read-only operations use `const`.
- `fgets` reads complete lines and `strtol` converts numeric choices.

## Project Structure

| File | Responsibility |
| --- | --- |
| `main.c` | Menu, input dispatch and application loop |
| `parking.h` | Capacity, vehicle structure and function declarations |
| `parking.c` | Input validation, entry, exit, lookup and availability |
| `README.md` | Usage and contribution guide |

## How to Compile and Run

Open a terminal in the `ParkEase` directory with GCC installed.

**Compile**

```sh
gcc -std=c99 -Wall -Wextra main.c parking.c -o parkease
```

**Run on Windows PowerShell**

```powershell
.\parkease.exe
```

**Run on Linux or macOS**

```sh
./parkease
```

## Application Workflow

1. Choose **1** and enter `MH31AB1234`, then `Rahul Sharma`. Select **1** for Car and choose slot **1**.
2. Repeat with `MH32CD5678`, `Amit Patil`, **2** for Bike and slot **2**.
3. Choose **3** to inspect the list, then **4** to check availability.
4. Choose **2** and enter `mh 31-ab1234`. ParkEase ignores case, spaces and hyphens when matching registrations. Slot **1** becomes available again.
5. Choose **5** to close the session.

## Sample Console Output

After the two entries, choices **3** and **4** produce these results.

```text
PARKED VEHICLES
Slot  Registration         Owner name          Type
---------------------------------------------------
01    MH31AB1234           Rahul Sharma        Car
02    MH32CD5678           Amit Patil          Bike

========== PARKING STATUS ==========
Total parking slots      : 20
Occupied parking slots   : 02
Available parking slots  : 18
====================================
```

## Future Enhancements

Possible directions include automatic slot selection, separate parking areas, reservations and a waiting list. Entry and exit timestamps could support duration-based billing, receipts and daily revenue reports. Persistent records could support history, backups and CSV export.

## Contribution Opportunities

Each row suggests a separate issue and a way to verify the change.

| Level | Task | Acceptance check |
| --- | --- | --- |
| Beginner | Show counts by vehicle type | Car and bike totals add up to the occupied count after an exit. |
| Beginner | Add a slot lookup | The operator can distinguish a free slot from an invalid number. |
| Intermediate | Search by owner | A partial name returns every matching parked vehicle without modifying records. |
| Intermediate | Export occupied slots to CSV | Names containing commas stay in a single column. |
| Advanced | Save and reload the lot | Restarting restores assignments. A malformed file cannot partially overwrite the lot. |
| Advanced | Add a waiting queue | When the lot is full, requests retain arrival order and duplicate registrations are rejected. |

## Contribution Guidelines

1. Check existing issues and pull requests for overlapping work. Describe the proposed change and expected behavior in an issue.
2. Create a focused branch and keep unrelated changes separate.
3. Follow the existing C99 style. Keep menu handling in `main.c` and parking logic in `parking.c`.
4. Compile with warnings enabled. Exercise normal and invalid inputs, including an empty lot, a full lot and reuse of a released slot.
5. Open a pull request linking the issue. Include the steps you tested and a short console example. Update this guide if the workflow changes.
## Quick Testing Checklist

Before submitting a pull request for ParkEase, verify these basics:

- **Empty lot check:** Choose option `3` (Display Parked Vehicles) and option `4` (Check Parking Availability) before adding any vehicles to confirm the empty-lot message and `0` occupied / `20` free counts.
- **Duplicate registration:** Try entering the same vehicle registration twice (including different casing, spaces, or hyphens) and verify the duplicate entry is rejected.
- **Unknown exit:** Choose option `2` (Vehicle Exit) with a registration that is not parked and confirm the lot records remain unchanged.
- **Slot reuse:** After removing a vehicle, add a new vehicle into that same released slot and verify the occupied and free counts update properly.
- **Session reset:** Confirm that exiting via option `5` clears all in-memory records as expected.

## Current Limitations

- Each session starts with 20 empty slots. Closing the application discards all vehicle records.
- Cars and bikes share the same slots. The operator selects each slot manually.
- Registration input accepts up to 19 bytes and owner names up to 49 bytes after trimming. Registration formats are not checked against regional rules.
- The application tracks current occupancy only. It does not calculate fees or keep a visit history.
