# VoteTrack manual test cases

Use a fresh session and disposable copy of the project for each row. Run the executable from the project directory. Each arrow means press Enter. Blank entries mean press Enter without typing. Send EOF with Ctrl+D on Unix or Ctrl+Z then Enter on Windows. Compare the listed output fragments in order of operation, ignoring padding. A leading ! marks text that must be absent.

Verification records reflect scripted replay of the manual steps on Linux using GCC or G++. The same sessions were also run with AddressSanitizer and UndefinedBehaviorSanitizer.

| ID | Scenario | Preconditions | Input | Execution steps | Expected output | Verification |
|---|---|---|---|---|---|---|
| VO-01 | Candidate | Fresh session with sample data | 1 → 1 → Ira Bell → Maple → 2 → 6 | Enter sequence, check candidate | Candidate registered · 1 Ira Bell Maple | Passed on Linux |
| VO-02 | Empty list | Fresh session with sample data | 2 → 6 | Enter sequence, check empty list | No candidates. | Passed on Linux |
| VO-03 | Register voter | Fresh session with sample data | 1 → 1 → Ira Bell → Maple → 3 → 11 → Lee Rai → 6 | Enter sequence, check register voter | Voter registered. | Passed on Linux |
| VO-04 | Duplicate voter | Fresh session with sample data | 1 → 1 → Ira Bell → Maple → 3 → 11 → Lee Rai → 3 → 11 → 6 | Enter sequence, check duplicate voter | Duplicate voter ID | Passed on Linux |
| VO-05 | Valid vote | Fresh session with sample data | 1 → 1 → Ira Bell → Maple → 3 → 11 → Lee Rai → 4 → 11 → 1 → y → 5 → 6 | Enter sequence, check valid vote | Vote recorded · 1 1 Ira Bell · Winner: Ira Bell (ID 1) | Passed on Linux |
| VO-06 | Repeated vote | Fresh session with sample data | 1 → 1 → Ira Bell → Maple → 3 → 11 → Lee Rai → 4 → 11 → 1 → y → 4 → 11 → 5 → 6 | Enter sequence, check repeated vote | Already voted · 1 1 Ira Bell | Passed on Linux |
| VO-07 | Unknown candidate | Fresh session with sample data | 1 → 1 → Ira Bell → Maple → 3 → 11 → Lee Rai → 4 → 11 → 9 → 4 → 11 → 1 → y → 6 | Enter sequence, check unknown candidate | Unknown candidate · Vote recorded | Passed on Linux |
| VO-08 | Tied leaders | Fresh session with sample data | 1 → 1 → Ira Bell → Maple → 3 → 11 → Lee Rai → 4 → 11 → 1 → y → 1 → 2 → Sam Noor → Cedar → 3 → 12 → Ash Day → 4 → 12 → 2 → y → 5 → 6 | Enter sequence, check tied leaders | Tie: Ira Bell (ID 1) Sam Noor (ID 2) | Passed on Linux |
| VO-09 | No votes | Fresh session with sample data | 1 → 1 → Ira Bell → Maple → 5 → 6 | Enter sequence, check no votes | No votes cast · !Winner: | Passed on Linux |
| VO-10 | Cancel vote | Fresh session with sample data | 1 → 1 → Ira Bell → Maple → 3 → 11 → Lee Rai → 4 → 11 → 1 → n → 5 → 6 | Enter sequence, check cancel vote | Vote cancelled · No votes cast | Passed on Linux |
| VO-11 | Unknown voter | Fresh session with sample data | 1 → 1 → Ira Bell → Maple → 4 → 100 → 6 | Enter sequence, check unknown voter | Unknown voter | Passed on Linux |
| VO-12 | Duplicate candidate | Fresh session with sample data | 1 → 1 → Ira Bell → Maple → 1 → 1 → 6 | Enter sequence, check duplicate candidate | Duplicate candidate ID | Passed on Linux |
| VO-13 | Zero ID | Fresh session with sample data | 3 → 0 → 1 → Example → 6 | Enter sequence, check zero id | from 1 to 999999 · Voter registered | Passed on Linux |
| VO-14 | No options | Fresh session with sample data | 4 → 6 | Enter sequence, check no options | Register candidates first | Passed on Linux |
| VO-15 | Maximum ID | Fresh session with sample data | 3 → 999999 → Lee → 6 | Enter sequence, check maximum id | Voter registered | Passed on Linux |
| VO-16 | Invalid choice | Fresh session with sample data | abc → 0 → 999999999999999999999999 → 6 | Enter sequence, check invalid choice | from 1 to 6 | Passed on Linux |
| VO-17 | Input ends | Fresh session with sample data | 1 → 1 → EOF | Enter sequence, check input ends | Session closed. | Passed on Linux |
| VO-18 | Ranked results | Three candidates registered in order; seven voters registered | 1 → 1 → Ira Bell → Maple → 1 → 2 → Sam Noor → Cedar → 1 → 3 → Ash Day → Pine → 3 → 11 → Voter One → 3 → 12 → Voter Two → 3 → 13 → Voter Three → 3 → 14 → Voter Four → 3 → 15 → Voter Five → 3 → 16 → Voter Six → 3 → 17 → Voter Seven → 4 → 11 → 1 → y → 4 → 12 → 1 → y → 4 → 13 → 1 → y → 4 → 14 → 2 → y → 4 → 15 → 2 → y → 4 → 16 → 2 → y → 4 → 17 → 3 → y → 5 → 6 | Register candidates and voters, cast votes, then view results | 1 1 3 Ira Bell · 1 2 3 Sam Noor · 3 3 1 Ash Day · Tie: · Ira Bell (ID 1) · Sam Noor (ID 2) | Pending local verification |