# Contributing to HotelDesk

Welcome to the JIT ACM Student Chapter community. Hotel staff need to know whether a room can be assigned and what to charge when its guest leaves. HotelDesk pairs each of ten rooms with its current guest. Staff can check vacancies, enter a stay and settle it in the same session.

Contributions across features and projects are welcome. Suggest original ideas, extend the proposals below and share improvements through issues and pull requests. **Your pull request is your submission.**

## Development environment and Git workflow

Run from the project directory with a C11 compiler. On Windows use MinGW-w64 with its bin directory on PATH. On Linux install GCC and G++ from your distribution. On macOS install the Command Line Tools with `xcode-select --install`. With Clang, substitute `clang` for `gcc`. 

Fork [the repository](https://github.com/jitacm/15-days-dev-c-cpp) with GitHub’s Fork button. Replace YOUR-USERNAME with your account name. Clone your fork, enter the project folder and create a branch.

```sh
git clone https://github.com/YOUR-USERNAME/15-days-dev-c-cpp.git
cd 15-days-dev-c-cpp/HotelDesk
git switch -c feature/hoteldesk-booking-cancellation
gcc -std=c11 -Wall -Wextra -Wpedantic -Iinclude src/main.c src/hotel.c src/utils.c -o hoteldesk
```

Use descriptive lowercase branch names such as `feature/hoteldesk-topic`, `fix/hoteldesk-topic` and `docs/hoteldesk-topic`. Start with `./hoteldesk` or `.\hoteldesk.exe` in PowerShell.

## Understanding the code

initialHotel sets up ten rooms. selectRoom passes the matching room to book or checkout. The rooms and bookings views read that same Hotel object.

Start with [src/main.c](src/main.c), then compare [include/hotel.h](include/hotel.h) with [src/hotel.c](src/hotel.c). Inspect [src/utils.c](src/utils.c) for input handling. Keep this behavior in mind during review.

Rooms 101–104 cost INR 1500, 105–108 cost INR 2500 and 109–110 cost INR 3500 per night. Total = rate × nights. Three nights at 1500 cost INR 4500. Declining the bill leaves the guest in place.

## Coding and documentation standards

- **C11** — Use standard headers, four spaces, descriptive lower camel case verbs for functions and PascalCase for record types. Keep terminal prompts outside reusable calculations where practical.
- **Headers** — Retain include guards. Declare public operations in the relevant header and keep private helpers in the implementation. Include what each file uses.
- **Memory** — Check capacity before appending, reserve room for the null terminator and never return a pointer to a local record.
- **Validation** — IDs range from 1 to 999999. Contacts need 7–15 digits and stays need 1–365 nights. Unknown rooms and occupied rooms return to the menu. No files are read at startup. Test EOF midway through each new prompt sequence.
- **Files** — Work with relative project paths and disposable test data. Check reads and writes, release handles and ask before replacing existing work. Pipe-separated practice stays with a header. Enter them manually. Room rates come from initialHotel. Guest data disappears on exit.
- **Documentation** — Update [the guide](README.md) and [test cases](tests/TEST_CASES.md) when changing a prompt, file format or observable result. Use fictional examples and distinguish proposals from working commands.

## Contribution catalog

These 25 proposals describe future work. The suggested approach is a starting point. Keep changes portable and explain design trade-offs.

## Beginner opportunities

### Core functionality · Beginner

#### Filter by category

**Beginner · Core functionality**  
Offer a category view for desk staff using the existing room types.

- **Expected behavior and acceptance check** — Suite returns 109 and 110, unknown types explain the choices.
- **Suggested files** — [src/hotel.c](src/hotel.c), [include/hotel.h](include/hotel.h), [src/main.c](src/main.c).
- **Suggested approach** — Compare category names in the room view.
- **Additional edge case** — sold-out category.

#### Find a guest

**Beginner · Core functionality**  
Match an active guest by numeric customer ID and show their room.

- **Expected behavior and acceptance check** — Find ID 7 after booking, then show no match after checkout.
- **Suggested files** — [src/hotel.c](src/hotel.c), [include/hotel.h](include/hotel.h), [src/main.c](src/main.c).
- **Suggested approach** — Inspect occupied guest fields only.
- **Additional edge case** — guest ID zero.

### Algorithms · Beginner

#### Filter by budget

**Beginner · Algorithms**  
Compare each rate with inclusive minimum and maximum bounds.

- **Expected behavior and acceptance check** — 1500 through 2500 includes eight rooms, inverted bounds are rejected.
- **Suggested files** — [src/hotel.c](src/hotel.c), [include/hotel.h](include/hotel.h).
- **Suggested approach** — Treat both endpoints as inclusive.
- **Additional edge case** — equal bounds.

### User experience · Beginner

#### Show a rate card

**Beginner · User experience**  
Group identical nightly rates into a short reference above booking.

- **Expected behavior and acceptance check** — Three tiers appear once each even when all suites are busy.
- **Suggested files** — [src/main.c](src/main.c), [src/hotel.c](src/hotel.c).
- **Suggested approach** — Derive tiers from room data.
- **Additional edge case** — two categories sharing a rate.

### Documentation · Beginner

#### Explain desk handovers

**Beginner · Documentation**  
Add a walkthrough of occupied rooms and the effect of closing the program.

- **Expected behavior and acceptance check** — Follow a declined checkout through a restart and identify exactly when data disappears.
- **Suggested files** — [README.md](README.md), [data/guests.txt](data/guests.txt).
- **Suggested approach** — Contrast live state with the printed register.
- **Additional edge case** — EOF during check-in.

### Testing · Beginner

#### Exercise the capacity boundary

**Beginner · Testing**  
Prepare a C test harness for ten occupied rooms and a subsequent release.

- **Expected behavior and acceptance check** — An eleventh request leaves all guests intact, one checkout frees one room.
- **Suggested files** — [tests/TEST_CASES.md](tests/TEST_CASES.md), [src/hotel.c](src/hotel.c).
- **Suggested approach** — Reuse a fixed sequence of guest IDs.
- **Additional edge case** — retry after release.

### Error handling · Beginner

#### Explain checkout failures

**Beginner · Error handling**  
Separate unknown room errors from inactive bookings and interrupted input.

- **Expected behavior and acceptance check** — Room 999, free 101 and EOF produce distinct outcomes without a bill.
- **Suggested files** — [src/hotel.c](src/hotel.c), [src/utils.c](src/utils.c).
- **Suggested approach** — Test selection and occupancy separately.
- **Additional edge case** — checkout immediately after checkout.

### Input validation · Beginner

#### Validate phone prefixes

**Beginner · Input validation**  
Separate an optional country prefix from the local contact before checking lengths.

- **Expected behavior and acceptance check** — Accept a documented prefix but reject a lone plus sign.
- **Suggested files** — [src/utils.c](src/utils.c), [src/hotel.c](src/hotel.c).
- **Suggested approach** — Keep the prefix separate from the digit count.
- **Additional edge case** — embedded plus sign.

## Intermediate opportunities

### Core functionality · Intermediate

#### Booking cancellation

**Intermediate · Core functionality**  
Review the guest and ask for confirmation before clearing a booking without billing.

- **Expected behavior and acceptance check** — Declining preserves the stay, accepting frees the room without a charge.
- **Suggested files** — [src/hotel.c](src/hotel.c), [include/hotel.h](include/hotel.h), [src/main.c](src/main.c).
- **Suggested approach** — Reuse the checkout preview without invoking settlement.
- **Additional edge case** — cancel an empty room.

#### Edit guest details

**Intermediate · Core functionality**  
Stage contact and name edits in a temporary record before confirming.

- **Expected behavior and acceptance check** — A bad phone leaves both old fields unchanged.
- **Suggested files** — [src/hotel.c](src/hotel.c), [include/hotel.h](include/hotel.h), [src/main.c](src/main.c).
- **Suggested approach** — Keep identity separate from editable fields.
- **Additional edge case** — empty replacement name.

#### Laundry charges

**Intermediate · Core functionality**  
Maintain item quantities for the current room and itemize checkout.

- **Expected behavior and acceptance check** — Two items at INR 50 add 100, a new guest inherits zero.
- **Suggested files** — [src/hotel.c](src/hotel.c), [include/hotel.h](include/hotel.h), [src/main.c](src/main.c).
- **Suggested approach** — Track quantities per stay.
- **Additional edge case** — negative item count.

#### Meal charges

**Intermediate · Core functionality**  
Attach a bounded list of priced meals to a stay and display a subtotal.

- **Expected behavior and acceptance check** — Reject a meal for an empty room and preserve totals at capacity.
- **Suggested files** — [src/hotel.c](src/hotel.c), [include/hotel.h](include/hotel.h), [src/main.c](src/main.c).
- **Suggested approach** — Define an item limit and checked subtotal.
- **Additional edge case** — very large item price.

### Data structures · Intermediate

#### Maintenance status

**Intermediate · Data structures**  
Introduce a room state for repairs and exclude it from availability.

- **Expected behavior and acceptance check** — Busy rooms cannot enter repair, reopened rooms can be booked.
- **Suggested files** — [src/hotel.c](src/hotel.c), [include/hotel.h](include/hotel.h).
- **Suggested approach** — Check status before booking and checkout.
- **Additional edge case** — checkout on a repair hold.

### Algorithms · Intermediate

#### Order rooms by price

**Intermediate · Algorithms**  
Sort a view of room indices with ties resolved by room number.

- **Expected behavior and acceptance check** — Equal rates retain numeric order and bookings keep their original rooms.
- **Suggested files** — [src/hotel.c](src/hotel.c), [include/hotel.h](include/hotel.h).
- **Suggested approach** — Use room numbers as secondary keys.
- **Additional edge case** — descending prices with ties.

### User experience · Intermediate

#### Occupancy snapshot

**Intermediate · User experience**  
Count occupied and available rooms and label the denominator.

- **Expected behavior and acceptance check** — An empty hotel shows zero percent and a full hotel shows 100 percent.
- **Suggested files** — [src/main.c](src/main.c), [src/hotel.c](src/hotel.c).
- **Suggested approach** — Count occupied slots from guest IDs.
- **Additional edge case** — maintenance excluded from the denominator.

### Performance optimization · Intermediate

#### Index room lookup

**Intermediate · Performance optimization**  
Compare a checked direct lookup for consecutive IDs with linear scanning.

- **Expected behavior and acceptance check** — Demonstrate identical results for 100 through 111 without out-of-range access.
- **Suggested files** — [src/hotel.c](src/hotel.c), [include/hotel.h](include/hotel.h).
- **Suggested approach** — Validate both ends before indexing.
- **Additional edge case** — nonconsecutive room IDs.

### Code quality · Intermediate

#### Separate pricing logic

**Intermediate · Code quality**  
Move bill calculation behind a typed interface independent of terminal input.

- **Expected behavior and acceptance check** — Verify rates for all tiers including 365 nights without reading stdin.
- **Suggested files** — [src/hotel.c](src/hotel.c), [include/hotel.h](include/hotel.h).
- **Suggested approach** — Pass rate and duration as explicit inputs.
- **Additional edge case** — zero or invalid duration.

### File handling · Intermediate

#### Printable invoice

**Intermediate · File handling**  
Write a confirmed checkout summary to a chosen local text file.

- **Expected behavior and acceptance check** — Include nights and rate, refuse an unconfirmed overwrite.
- **Suggested files** — [src/hotel.c](src/hotel.c), [include/hotel.h](include/hotel.h), [README.md](README.md).
- **Suggested approach** — Prepare the invoice before erasing the guest.
- **Additional edge case** — unwritable output folder.

### Input validation · Intermediate

#### Discount rules

**Intermediate · Input validation**  
Define percent bounds and a documented rounding rule for reduced bills.

- **Expected behavior and acceptance check** — Zero leaves the bill intact, 101 percent is rejected.
- **Suggested files** — [src/utils.c](src/utils.c), [src/hotel.c](src/hotel.c).
- **Suggested approach** — Define the smallest currency unit first.
- **Additional edge case** — fractional rupee result.

## Advanced opportunities

### Core functionality · Advanced

#### Configurable taxes

**Advanced · Core functionality**  
Separate tax rules from room rates and document treatment of discounts.

- **Expected behavior and acceptance check** — A zero rate leaves totals intact and an invalid rate cannot be committed.
- **Suggested files** — [src/hotel.c](src/hotel.c), [include/hotel.h](include/hotel.h), [src/main.c](src/main.c).
- **Suggested approach** — Define the taxable subtotal separately.
- **Additional edge case** — discount greater than subtotal.

### Data structures · Advanced

#### Multiple-room parties

**Advanced · Data structures**  
Model guest groups separately from room occupancy and validate the complete request.

- **Expected behavior and acceptance check** — If the last room is busy no earlier room changes.
- **Suggested files** — [src/hotel.c](src/hotel.c), [include/hotel.h](include/hotel.h).
- **Suggested approach** — Review the full party before assigning rooms.
- **Additional edge case** — duplicate room in a group.

#### Stay history

**Advanced · Data structures**  
Archive completed stays separately from the active guest field.

- **Expected behavior and acceptance check** — Two stays by a returning guest remain distinguishable after room reuse.
- **Suggested files** — [src/hotel.c](src/hotel.c), [include/hotel.h](include/hotel.h).
- **Suggested approach** — Separate past visits from live guest IDs.
- **Additional edge case** — same ID with changed contact.

### Algorithms · Advanced

#### Date-based reservations

**Advanced · Algorithms**  
Represent stays as arrival and departure intervals and detect overlaps.

- **Expected behavior and acceptance check** — Adjacent stays succeed while a contained interval conflicts.
- **Suggested files** — [src/hotel.c](src/hotel.c), [include/hotel.h](include/hotel.h).
- **Suggested approach** — Document the departure boundary.
- **Additional edge case** — same-day arrival and departure.

### File handling · Advanced

#### Restore saved stays

**Advanced · File handling**  
Define a versioned room snapshot and validate every guest before replacing memory.

- **Expected behavior and acceptance check** — Round-trip two stays and reject a duplicate room without partial restoration.
- **Suggested files** — [src/hotel.c](src/hotel.c), [include/hotel.h](include/hotel.h), [README.md](README.md).
- **Suggested approach** — Validate a temporary inventory against room definitions.
- **Additional edge case** — truncated last record.

#### Revenue journal

**Advanced · File handling**  
Record completed checkout totals with a business date for daily summaries.

- **Expected behavior and acceptance check** — Cancelled checkouts add nothing and separate dates remain distinct.
- **Suggested files** — [src/hotel.c](src/hotel.c), [include/hotel.h](include/hotel.h), [README.md](README.md).
- **Suggested approach** — Use an event record per settlement.
- **Additional edge case** — retry after a failed journal write.

## Compilation and testing

Run the direct command above with warnings enabled, then run `make -B` if Make is available. Replay [the scenarios](tests/TEST_CASES.md) from fresh sessions. Include a normal path, invalid input, boundary values and cancellation where applicable. Check this regression explicitly.

> Why does a room stay occupied? Checkout releases it only after y or Y. A declined quote preserves the guest.

Record compiler, platform, exact inputs and observed results. Mark any unrun checks honestly. Keep local binaries and personal fixtures out of commits.

## Commits and pull requests

Review `git diff` and stage the relevant paths. Example commit messages are `feat(hoteldesk): add booking cancellation` and `docs(hoteldesk): explain guests sample data`.

Push with `git push -u origin feature/hoteldesk-booking-cancellation` if using the example branch. Open **Compare & pull request** against the upstream default branch. Identify HotelDesk in the title, link relevant issues and include evidence using this template.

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
Project: HotelDesk
Compiler, platform and revision:
Starting state and sample files:
Exact input sequence:
Expected result:
Actual result and error text:
Reproduction frequency:
```

### Feature request template

```md
Project: HotelDesk
User need:
Example interaction:
Expected behavior and boundary cases:
Impact on existing records or files:
Suggested verification:
```

## Community guidelines

Welcome new contributors. Explain feedback with examples, credit prior work and discuss disagreements respectfully. Protect personal information in sample records, terminal logs and issue reports.
