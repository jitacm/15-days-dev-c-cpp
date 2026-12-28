# HotelDesk manual test cases

Use a fresh session and disposable copy of the project for each row. Run the executable from the project directory. Each arrow means press Enter. Blank entries mean press Enter without typing. Send EOF with Ctrl+D on Unix or Ctrl+Z then Enter on Windows. Compare the listed output fragments in order of operation, ignoring padding. A leading ! marks text that must be absent.

Verification records reflect scripted replay of the manual steps on Linux using GCC or G++. The same sessions were also run with AddressSanitizer and UndefinedBehaviorSanitizer.

| ID | Scenario | Preconditions | Input | Execution steps | Expected output | Verification |
|---|---|---|---|---|---|---|
| HO-01 | Book standard | Fresh session with sample data | 3 → 101 → 7 → Riya Sen → 0000000001 → 3 → 6 | Enter sequence, check book standard | Booked room 101 for Riya Sen. | Passed on Linux |
| HO-02 | All rooms | Fresh session with sample data | 1 → 6 | Enter sequence, check all rooms | 101 Standard 1500 Available · 110 Suite 3500 Available | Passed on Linux |
| HO-03 | Available only | Fresh session with sample data | 3 → 101 → 7 → Riya Sen → 0000000001 → 3 → 2 → 6 | Enter sequence, check available only | 102 Standard · !101 Standard | Passed on Linux |
| HO-04 | Occupied | Fresh session with sample data | 3 → 101 → 7 → Riya Sen → 0000000001 → 3 → 3 → 101 → 6 | Enter sequence, check occupied | Room occupied. | Passed on Linux |
| HO-05 | Unknown room | Fresh session with sample data | 3 → 99 → 6 | Enter sequence, check unknown room | Unknown room. | Passed on Linux |
| HO-06 | Negative nights | Fresh session with sample data | 3 → 101 → 7 → Riya Sen → 0000000001 → -2 → 3 → 6 | Enter sequence, check negative nights | from 1 to 365 · Booked room | Passed on Linux |
| HO-07 | Bill and release | Fresh session with sample data | 3 → 101 → 7 → Riya Sen → 0000000001 → 3 → 5 → 101 → y → 2 → 6 | Enter sequence, check bill and release | Total INR 4500 · Checkout complete · 101 Standard 1500 Available | Passed on Linux |
| HO-08 | Free checkout | Fresh session with sample data | 5 → 101 → 6 | Enter sequence, check free checkout | already free | Passed on Linux |
| HO-09 | Cancel checkout | Fresh session with sample data | 3 → 101 → 7 → Riya Sen → 0000000001 → 3 → 5 → 101 → n → 4 → 6 | Enter sequence, check cancel checkout | Booking retained · 101 7 3 Riya Sen | Passed on Linux |
| HO-10 | No bookings | Fresh session with sample data | 4 → 6 | Enter sequence, check no bookings | No current bookings | Passed on Linux |
| HO-11 | Duplicate customer | Fresh session with sample data | 3 → 101 → 7 → Riya Sen → 0000000001 → 3 → 3 → 102 → 7 → 6 | Enter sequence, check duplicate customer | Customer already booked | Passed on Linux |
| HO-12 | Contact validation | Fresh session with sample data | 3 → 109 → 8 → Dev Roy → abc → 0000000002 → 365 → 5 → 109 → y → 6 | Enter sequence, check contact validation | Invalid contact · Total INR 1277500 | Passed on Linux |
| HO-13 | Blank guest | Fresh session with sample data | 3 → 101 → 7 →  → Riya Sen → 0000000001 → 3 → 6 | Enter sequence, check blank guest | Enter 1 to 50 · Booked room | Passed on Linux |
| HO-14 | Reuse | Fresh session with sample data | 3 → 101 → 7 → Riya Sen → 0000000001 → 3 → 5 → 101 → y → 3 → 101 → 7 → Riya Sen → 0000000001 → 3 → 4 → 6 | Enter sequence, check reuse | Checkout complete · 101 7 3 Riya Sen | Passed on Linux |
| HO-15 | Full hotel | Fresh session with sample data | 3 → 101 → 1 → Guest → 0000001 → 1 → 3 → 102 → 2 → Guest → 0000001 → 1 → 3 → 103 → 3 → Guest → 0000001 → 1 → 3 → 104 → 4 → Guest → 0000001 → 1 → 3 → 105 → 5 → Guest → 0000001 → 1 → 3 → 106 → 6 → Guest → 0000001 → 1 → 3 → 107 → 7 → Guest → 0000001 → 1 → 3 → 108 → 8 → Guest → 0000001 → 1 → 3 → 109 → 9 → Guest → 0000001 → 1 → 3 → 110 → 10 → Guest → 0000001 → 1 → 2 → 6 | Enter sequence, check full hotel | No available rooms | Passed on Linux |
| HO-16 | Invalid choice | Fresh session with sample data | abc → 0 → 999999999999999999999999 → 6 | Enter sequence, check invalid choice | from 1 to 6 | Passed on Linux |
| HO-17 | Input ends | Fresh session with sample data | 3 → 101 → EOF | Enter sequence, check input ends | Session closed. | Passed on Linux |
