# TextPad manual test cases

Use a fresh session and disposable copy of the project for each row. Run the executable from the project directory. Each arrow means press Enter. Blank entries mean press Enter without typing. Send EOF with Ctrl+D on Unix or Ctrl+Z then Enter on Windows. Compare the listed output fragments in order of operation, ignoring padding. A leading ! marks text that must be absent.

Verification records reflect scripted replay of the manual steps on Linux using GCC or G++. The same sessions were also run with AddressSanitizer and UndefinedBehaviorSanitizer.

| ID | Scenario | Preconditions | Input | Execution steps | Expected output | Verification |
|---|---|---|---|---|---|---|
| TE-01 | New document | Fresh session with sample data | 1 → 3 → 9 | Enter sequence, check new document | New document ready · Empty document | Passed on Linux |
| TE-02 | Read sample | Fresh session with sample data | 2 → data/notes.txt → 3 → 9 | Enter sequence, check read sample | Opened 3 lines · 1 \| Field notes | Passed on Linux |
| TE-03 | Missing file | Fresh session with sample data | 2 → absent.txt → 9 | Enter sequence, check missing file | File missing or inaccessible | Passed on Linux |
| TE-04 | Invalid index | Fresh session with sample data | 2 → data/notes.txt → 5 → 0 → 4 → 2 → Test → 3 → 9 → y | Enter sequence, check invalid index | from 1 to 3 · 2 \| Test | Passed on Linux |
| TE-05 | Empty edit | Fresh session with sample data | 5 → 9 | Enter sequence, check empty edit | Empty document | Passed on Linux |
| TE-06 | Save new | Fresh session with sample data | 4 → Hello → 7 → out.txt → 2 → out.txt → 3 → 9 | Enter sequence, check save new | Saved out.txt · 1 \| Hello | Passed on Linux |
| TE-07 | Discard warning | Fresh session with sample data | 4 → Draft → 1 → n → 3 → 9 → y | Enter sequence, check discard warning | Discard unsaved changes · 1 \| Draft | Passed on Linux |
| TE-08 | Refuse overwrite | Fresh session with sample data | 2 → data/notes.txt → 4 → New → 7 → n → 9 → y | Enter sequence, check refuse overwrite | Overwrite data/notes.txt · Save cancelled | Passed on Linux |
| TE-09 | Confirm overwrite | Fresh session with sample data | 2 → data/notes.txt → 4 → New → 7 → y → 2 → data/notes.txt → 3 → 9 | Enter sequence, check confirm overwrite | Saved data/notes.txt · Opened 4 lines · 4 \| New | Passed on Linux |
| TE-10 | Save As | Fresh session with sample data | 2 → data/notes.txt → 8 → copy.txt → 9 | Enter sequence, check save as | Saved copy.txt · File: copy.txt | Passed on Linux |
| TE-11 | Delete | Fresh session with sample data | 2 → data/notes.txt → 6 → 1 → y → 3 → 9 → y | Enter sequence, check delete | Line deleted · 1 \| Meet at the east gate. | Passed on Linux |
| TE-12 | Cancel delete | Fresh session with sample data | 2 → data/notes.txt → 6 → 1 → n → 3 → 9 | Enter sequence, check cancel delete | 1 \| Field notes | Passed on Linux |
| TE-13 | Write failure | Fresh session with sample data | 4 → Keep → 7 → missing/out.txt → 3 → 9 → y | Enter sequence, check write failure | Cannot write file · 1 \| Keep | Passed on Linux |
| TE-14 | Decline open | Fresh session with sample data | 4 → Keep → 2 → data/notes.txt → n → 3 → 9 → y | Enter sequence, check decline open | 1 \| Keep | Passed on Linux |
| TE-15 | Empty line | Fresh session with sample data | 4 →  → 7 → out.txt → 2 → out.txt → 9 | Enter sequence, check empty line | Opened 1 lines. | Passed on Linux |
| TE-16 | Exit warning | Fresh session with sample data | 4 → Draft → 9 → n → 3 → 9 → y | Enter sequence, check exit warning | 1 \| Draft | Passed on Linux |
| TE-17 | Invalid choice | Fresh session with sample data | abc → 0 → 999999999999999999999999 → 9 | Enter sequence, check invalid choice | from 1 to 11 | Passed on Linux |
| TE-18 | Input ends | Fresh session with sample data | 4 → Draft → EOF | Enter sequence, check input ends | Unsaved edits lost | Passed on Linux |
| TE-19 | Find text | Fresh session with sample data | 2 → data/notes.txt → 10 → e → n → 9 | Enter sequence, check find text | Line 1, matches 2 \| Field notes · Line 2, matches 5 \| Meet at the east gate. · Total matches 8, lines 3. | Passed on Windows |
| TE-20 | Replace all | Fresh session with sample data | 2 → data/notes.txt → 11 → NOTE → y → memo → y → 3 → 9 → y | Enter sequence, check replace all | Matches replaced: 2. · 1 \| Field memos · 3 \| Bring a memobook. · Discard unsaved changes | Passed on Windows |
| TE-21 | Decline replace | Fresh session with sample data | 2 → data/notes.txt → 11 → note → n → memo → n → 3 → 9 | Enter sequence, check decline replace | Nothing replaced. · 1 \| Field notes · Session closed. | Passed on Windows |
| TE-22 | Search without a match | Fresh session with sample data | 10 → 2 → data/notes.txt → 10 →  → 10 → Field  notes → n → 11 → zebra → n → 9 | Enter sequence, check search without a match | Empty document. · Enter some text to find. · No matches. · No matches. · Session closed. | Passed on Windows |
