# TextPad manual test cases

Use a fresh session and disposable copy of the project for each row. Run the executable from the project directory. Each arrow means press Enter. Blank entries mean press Enter without typing. Send EOF with Ctrl+D on Unix or Ctrl+Z then Enter on Windows. Compare the listed output fragments in order of operation, ignoring padding. A leading ! marks text that must be absent.

Verification records reflect scripted replay of the manual steps on Linux using GCC or G++. The same sessions were also run with AddressSanitizer and UndefinedBehaviorSanitizer.

| ID | Scenario | Preconditions | Input | Execution steps | Expected output | Verification |
|---|---|---|---|---|---|---|
| TE-01 | New document | Fresh session with sample data | 1 → 3 → 10 | Enter sequence, check new document | New document ready · Empty document | Existing |
| TE-02 | Read sample | Fresh session with sample data | 2 → data/notes.txt → 3 → 10 | Enter sequence, check read sample | Opened 3 lines · 1 \| Field notes | Existing |
| TE-03 | Missing file | Fresh session with sample data | 2 → absent.txt → 10 | Enter sequence, check missing file | File missing or inaccessible | Existing |
| TE-04 | Invalid index | Fresh session with sample data | 2 → data/notes.txt → 5 → 0 → 4 → 2 → Test → 3 → 10 → y | Enter sequence, check invalid index | from 1 to 3 · 2 \| Test | Existing |
| TE-05 | Empty edit | Fresh session with sample data | 5 → 10 | Enter sequence, check empty edit | Empty document | Existing |
| TE-06 | Save new | Fresh session with sample data | 4 → Hello → 7 → out.txt → 2 → out.txt → 3 → 10 | Enter sequence, check save new | Saved out.txt · 1 \| Hello | Existing |
| TE-07 | Discard warning | Fresh session with sample data | 4 → Draft → 1 → n → 3 → 10 → y | Enter sequence, check discard warning | Discard unsaved changes · 1 \| Draft | Existing |
| TE-08 | Refuse overwrite | Fresh session with sample data | 2 → data/notes.txt → 4 → New → 7 → n → 10 → y | Enter sequence, check refuse overwrite | Overwrite data/notes.txt · Save cancelled | Existing |
| TE-09 | Confirm overwrite | Fresh session with sample data | 2 → data/notes.txt → 4 → New → 7 → y → 2 → data/notes.txt → 3 → 10 | Enter sequence, check confirm overwrite | Saved data/notes.txt · Opened 4 lines · 4 \| New | Existing |
| TE-10 | Save As | Fresh session with sample data | 2 → data/notes.txt → 8 → copy.txt → 10 | Enter sequence, check save as | Saved copy.txt · File: copy.txt | Existing |
| TE-11 | Delete | Fresh session with sample data | 2 → data/notes.txt → 6 → 1 → y → 3 → 10 → y | Enter sequence, check delete | Line deleted · 1 \| Meet at the east gate. | Existing |
| TE-12 | Cancel delete | Fresh session with sample data | 2 → data/notes.txt → 6 → 1 → n → 3 → 10 | Enter sequence, check cancel delete | 1 \| Field notes | Existing |
| TE-13 | Write failure | Fresh session with sample data | 4 → Keep → 7 → missing/out.txt → 3 → 10 → y | Enter sequence, check write failure | Cannot write file · 1 \| Keep | Existing |
| TE-14 | Decline open | Fresh session with sample data | 4 → Keep → 2 → data/notes.txt → n → 3 → 10 → y | Enter sequence, check decline open | 1 \| Keep | Existing |
| TE-15 | Empty line | Fresh session with sample data | 4 →  → 7 → out.txt → 2 → out.txt → 10 | Enter sequence, check empty line | Opened 1 lines. | Existing |
| TE-16 | Exit warning | Fresh session with sample data | 4 → Draft → 10 → n → 3 → 10 → y | Enter sequence, check exit warning | 1 \| Draft | Existing |
| TE-17 | Invalid choice | Fresh session with sample data | abc → 0 → 999999999999999999999999 → 10 | Enter sequence, check invalid choice | from 1 to 10 | Existing |
| TE-18 | Input ends | Fresh session with sample data | 4 → Draft → EOF | Enter sequence, check input ends | Unsaved edits lost | Existing |
| TE-19 | Find one line | Open data/notes.txt | 9 → east → 10 | Search for a word in the sample | Match on line 2 · Found 1 matching line(s). | Added; run locally |
| TE-20 | Repeated matches on one line | Open data/notes.txt | 9 → e → 10 | Search for a character appearing more than once on a row | Each matching row is listed once | Added; run locally |
| TE-21 | Empty search | Open data/notes.txt | 9 → [empty] → 10 | Submit an empty query | Search text cannot be empty. | Added; run locally |
| TE-22 | No results | Open data/notes.txt | 9 → missing-word → 10 | Search for absent text | No matches found. | Added; run locally |
