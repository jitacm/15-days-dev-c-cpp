# Contributing to VoteTrack

Welcome to the JIT ACM Student Chapter community. VoteTrack models a fictional classroom contest. Register candidates and voters, simulate ballot submission and examine counts as participation changes. All identities and groups in the example are invented.

Contributions across features and projects are welcome. Suggest original ideas, extend the proposals below and share improvements through issues and pull requests. **Your pull request is your submission.**

## Development environment and Git workflow

Run from the project directory with a C11 compiler. On Windows use MinGW-w64 with its bin directory on PATH. On Linux install GCC and G++ from your distribution. On macOS install the Command Line Tools with `xcode-select --install`. With Clang, substitute `clang` for `gcc`. 

Fork [the repository](https://github.com/jitacm/15-days-dev-c-cpp) with GitHub’s Fork button. Replace YOUR-USERNAME with your account name. Clone your fork, enter the project folder and create a branch.

```sh
git clone https://github.com/YOUR-USERNAME/15-days-dev-c-cpp.git
cd 15-days-dev-c-cpp/VoteTrack
git switch -c feature/votetrack-result-sorting
gcc -std=c11 -Wall -Wextra -Wpedantic -Iinclude src/main.c src/election.c src/utils.c -o votetrack
```

Use descriptive lowercase branch names such as `feature/votetrack-topic`, `fix/votetrack-topic` and `docs/votetrack-topic`. Start with `./votetrack` or `.\votetrack.exe` in PowerShell.

## Understanding the code

The menu owns an Election. addCandidate and addVoter populate separate arrays. cast checks both indices before updating a participation flag and a counter. results reads only candidates.

Start with [src/main.c](src/main.c), then compare [include/election.h](include/election.h) with [src/election.c](src/election.c). Inspect [src/utils.c](src/utils.c) for input handling. Keep this behavior in mind during review.

Track the largest count and the number of candidates at that count. A larger tally resets the leader count. A second pass prints matching candidates. Counts 1, 1 give a tie. Counts 0, 0 give no winner.

## Coding and documentation standards

- **C11** — Use standard headers, four spaces, descriptive lower camel case verbs for functions and PascalCase for record types. Keep terminal prompts outside reusable calculations where practical.
- **Headers** — Retain include guards. Declare public operations in the relevant header and keep private helpers in the implementation. Include what each file uses.
- **Memory** — Check capacity before appending, reserve room for the null terminator and never return a pointer to a local record.
- **Validation** — Use IDs from 1 to 999999, unique within each list. Names allow 30 bytes and groups 20. Capacity is 30 candidates and 500 voters. Invalid selections consume no vote. Files are unnecessary at runtime. Test EOF midway through each new prompt sequence.
- **Files** — Work with relative project paths and disposable test data. Check reads and writes, release handles and ask before replacing existing work. Two pipe-separated sections list candidates and voters for manual entry. They contain no preferences. Restarting clears registrations, totals and participation flags.
- **Documentation** — Update [the guide](README.md) and [test cases](tests/TEST_CASES.md) when changing a prompt, file format or observable result. Use fictional examples and distinguish proposals from working commands.

## Contribution catalog

These 25 proposals describe future work. The suggested approach is a starting point. Keep changes portable and explain design trade-offs.

## Beginner opportunities

### Core functionality · Beginner

#### Find a candidate

**Beginner · Core functionality**  
Offer an ID-based profile using the existing candidate lookup.

- **Expected behavior and acceptance check** — A missing ID gives a clear message and no change to counts.
- **Suggested files** — [src/election.c](src/election.c), [include/election.h](include/election.h), [src/main.c](src/main.c).
- **Suggested approach** — Reuse candidateIndex for read-only lookups.
- **Additional edge case** — ID at the upper bound.

#### Find a voter

**Beginner · Core functionality**  
Look up a fictional ID and show participation status only.

- **Expected behavior and acceptance check** — A participant changes from pending to voted without displaying a preference.
- **Suggested files** — [src/election.c](src/election.c), [include/election.h](include/election.h), [src/main.c](src/main.c).
- **Suggested approach** — Limit profile output to registration fields.
- **Additional edge case** — unregistered ID.

### Algorithms · Beginner

#### Vote shares

**Beginner · Algorithms**  
Compute candidate percentages against total votes cast.

- **Expected behavior and acceptance check** — One of four displays 25 percent and zero votes avoids division.
- **Suggested files** — [src/election.c](src/election.c), [include/election.h](include/election.h).
- **Suggested approach** — Define the denominator before rounding.
- **Additional edge case** — three equal shares.

### User experience · Beginner

#### Show remaining voters

**Beginner · User experience**  
Count unmarked participation flags alongside the register size.

- **Expected behavior and acceptance check** — Two registrations and one vote leave one pending.
- **Suggested files** — [src/main.c](src/main.c), [src/election.c](src/election.c).
- **Suggested approach** — Compare marked and unmarked totals.
- **Additional edge case** — all voters have voted.

### Documentation · Beginner

#### Explain election privacy limits

**Beginner · Documentation**  
Diagram which fields change during a fictional ballot and describe terminal visibility.

- **Expected behavior and acceptance check** — Include a cancelled ballot and explain why the simulator cannot ensure secrecy.
- **Suggested files** — [README.md](README.md), [data/election.txt](data/election.txt).
- **Suggested approach** — Trace both arrays before and after a ballot.
- **Additional edge case** — failed confirmation.

### Testing · Beginner

#### Exercise ties

**Beginner · Testing**  
Build repeatable fixtures for two leaders and a lower total.

- **Expected behavior and acceptance check** — A 2-2-1 split names exactly two leaders, zero votes gives none.
- **Suggested files** — [tests/TEST_CASES.md](tests/TEST_CASES.md), [src/election.c](src/election.c).
- **Suggested approach** — Compare the set of leader IDs.
- **Additional edge case** — all candidates tied.

### Error handling · Beginner

#### Describe registration limits

**Beginner · Error handling**  
Show remaining capacity when a registration cannot be accepted.

- **Expected behavior and acceptance check** — The 31st candidate does not affect the voter count.
- **Suggested files** — [src/election.c](src/election.c), [src/utils.c](src/utils.c).
- **Suggested approach** — Read remaining slots from the capacity constants.
- **Additional edge case** — full voter roll.

### Input validation · Beginner

#### Reject blank groups consistently

**Beginner · Input validation**  
Define whitespace handling for candidate group names including tabs.

- **Expected behavior and acceptance check** — An all-tab entry is rejected and ordinary internal spaces survive.
- **Suggested files** — [src/utils.c](src/utils.c), [src/election.c](src/election.c).
- **Suggested approach** — Check trimmed byte length.
- **Additional edge case** — group exactly 20 bytes.

## Intermediate opportunities

### Core functionality · Intermediate

#### Edit candidate profile

**Intermediate · Core functionality**  
Review proposed name and group changes without changing the ID.

- **Expected behavior and acceptance check** — Declining keeps both fields and the existing tally.
- **Suggested files** — [src/election.c](src/election.c), [include/election.h](include/election.h), [src/main.c](src/main.c).
- **Suggested approach** — Retain the old record until confirmation.
- **Additional edge case** — new profile matches a peer.

#### Remove a candidate before voting

**Intermediate · Core functionality**  
Check whether any votes exist before allowing confirmed removal.

- **Expected behavior and acceptance check** — Removing a middle entry preserves neighbors and fails after voting starts.
- **Suggested files** — [src/election.c](src/election.c), [include/election.h](include/election.h), [src/main.c](src/main.c).
- **Suggested approach** — Identify candidates by stable IDs during compaction.
- **Additional edge case** — removing the last option.

#### Abstention option

**Intermediate · Core functionality**  
Track a separate fictional abstention total with repeat-vote protection.

- **Expected behavior and acceptance check** — An abstention consumes eligibility but never wins as a candidate.
- **Suggested files** — [src/election.c](src/election.c), [include/election.h](include/election.h), [src/main.c](src/main.c).
- **Suggested approach** — Keep abstentions outside the candidate array.
- **Additional edge case** — no candidate receives a vote.

#### Confirmed poll reset

**Intermediate · Core functionality**  
Preview record counts before discarding the session.

- **Expected behavior and acceptance check** — Decline preserves totals, confirm clears both registers.
- **Suggested files** — [src/election.c](src/election.c), [include/election.h](include/election.h), [src/main.c](src/main.c).
- **Suggested approach** — Confirm before modifying either registry.
- **Additional edge case** — EOF at the confirmation prompt.

### Data structures · Intermediate

#### Election phases

**Intermediate · Data structures**  
Model registration, voting and closed phases with explicit transitions.

- **Expected behavior and acceptance check** — A closed poll refuses ballots while results remain readable.
- **Suggested files** — [src/election.c](src/election.c), [include/election.h](include/election.h).
- **Suggested approach** — List valid actions for each phase.
- **Additional edge case** — attempt to reopen a closed poll.

### Algorithms · Intermediate

#### Rank results

**Intermediate · Algorithms**  
Order a separate results view by descending votes and define equal ranks.

- **Expected behavior and acceptance check** — A 3-3-1 tally gives both leaders equal rank and preserves registration order.
- **Suggested files** — [src/election.c](src/election.c), [include/election.h](include/election.h).
- **Suggested approach** — Rank indices separately from the candidate array.
- **Additional edge case** — every candidate tied.

#### Measure turnout

**Intermediate · Algorithms**  
Calculate participation from registered voters and voted flags.

- **Expected behavior and acceptance check** — Two votes among five show 40 percent, empty rolls show no percentage.
- **Suggested files** — [src/election.c](src/election.c), [include/election.h](include/election.h).
- **Suggested approach** — Use participation flags independently of totals.
- **Additional edge case** — all voters abstain.

### User experience · Intermediate

#### Text distribution chart

**Intermediate · User experience**  
Scale bars to a fixed terminal width relative to the largest count.

- **Expected behavior and acceptance check** — A zero count draws no bar and 500 votes fit the chosen width.
- **Suggested files** — [src/main.c](src/main.c), [src/election.c](src/election.c).
- **Suggested approach** — Scale against a nonzero maximum.
- **Additional edge case** — one vote against 499.

### Performance optimization · Intermediate

#### Accelerate voter lookup

**Intermediate · Performance optimization**  
Compare an auxiliary sorted ID index with current scans on a full register.

- **Expected behavior and acceptance check** — First, last and missing IDs agree before and after new registrations.
- **Suggested files** — [src/election.c](src/election.c), [include/election.h](include/election.h).
- **Suggested approach** — Compare hit and miss workloads.
- **Additional edge case** — lookup after removal.

### Code quality · Intermediate

#### Isolate tally calculation

**Intermediate · Code quality**  
Extract leader selection from printing so callers can inspect results.

- **Expected behavior and acceptance check** — Return no leaders for zero votes and all top IDs for ties.
- **Suggested files** — [src/election.c](src/election.c), [include/election.h](include/election.h).
- **Suggested approach** — Specify how an empty result is represented.
- **Additional edge case** — no candidates registered.

### File handling · Intermediate

#### Export totals

**Intermediate · File handling**  
Write candidate IDs, names and counts to a local report without voter data.

- **Expected behavior and acceptance check** — A comma in a name remains one field and voter names are absent.
- **Suggested files** — [src/election.c](src/election.c), [include/election.h](include/election.h), [README.md](README.md).
- **Suggested approach** — List exportable fields explicitly.
- **Additional edge case** — name containing quotation marks.

## Advanced opportunities

### Data structures · Advanced

#### Multiple classroom elections

**Advanced · Data structures**  
Give each simulated contest its own pair of registries.

- **Expected behavior and acceptance check** — A vote in one contest leaves the same fictional ID eligible in another.
- **Suggested files** — [src/election.c](src/election.c), [include/election.h](include/election.h).
- **Suggested approach** — Scope participation flags to a contest.
- **Additional edge case** — duplicate contest name.

#### Configurable register sizes

**Advanced · Data structures**  
Make effective limits configurable within safe allocated bounds.

- **Expected behavior and acceptance check** — Reject sizes below current occupancy and above storage capacity.
- **Suggested files** — [src/election.c](src/election.c), [include/election.h](include/election.h).
- **Suggested approach** — Validate requested sizes before applying them.
- **Additional edge case** — zero size.

### Testing · Advanced

#### Check ballot invariants

**Advanced · Testing**  
Generate repeatable sequences of valid, cancelled and repeated submissions.

- **Expected behavior and acceptance check** — After each operation aggregate votes equal marked voters in the basic simulator.
- **Suggested files** — [tests/TEST_CASES.md](tests/TEST_CASES.md), [src/election.c](src/election.c).
- **Suggested approach** — Log the replay seed and action index.
- **Additional edge case** — vote after denied submission.

### File handling · Advanced

#### Save fictional voter rolls

**Advanced · File handling**  
Specify a versioned roll format with participation flags and no choices.

- **Expected behavior and acceptance check** — Duplicate IDs invalidate the import and leave memory intact.
- **Suggested files** — [src/election.c](src/election.c), [include/election.h](include/election.h), [README.md](README.md).
- **Suggested approach** — Validate ID uniqueness in a staging roll.
- **Additional edge case** — file ends inside a name.

#### Restore election aggregates

**Advanced · File handling**  
Validate a saved set of candidate totals against its matching session metadata.

- **Expected behavior and acceptance check** — Reject negative totals and mismatched participation counts before loading.
- **Suggested files** — [src/election.c](src/election.c), [include/election.h](include/election.h), [README.md](README.md).
- **Suggested approach** — Check tally bounds against the roll.
- **Additional edge case** — no matching session.

### Input validation · Advanced

#### Screen duplicate profiles

**Advanced · Input validation**  
Normalize case and spacing to warn on repeated name and group pairs.

- **Expected behavior and acceptance check** — Flag matching profiles while allowing distinct people after explicit review.
- **Suggested files** — [src/utils.c](src/utils.c), [src/election.c](src/election.c).
- **Suggested approach** — Compare normalized fields without changing display names.
- **Additional edge case** — same name in different groups.

## Compilation and testing

Run the direct command above with warnings enabled, then run `make -B` if Make is available. Replay [the scenarios](tests/TEST_CASES.md) from fresh sessions. Include a normal path, invalid input, boundary values and cancellation where applicable. Check this regression explicitly.

> Can two candidates share a name? Yes. Use the displayed IDs to distinguish them.

Record compiler, platform, exact inputs and observed results. Mark any unrun checks honestly. Keep local binaries and personal fixtures out of commits.

## Commits and pull requests

Review `git diff` and stage the relevant paths. Example commit messages are `feat(votetrack): add result sorting` and `docs(votetrack): explain election sample data`.

Push with `git push -u origin feature/votetrack-result-sorting` if using the example branch. Open **Compare & pull request** against the upstream default branch. Identify VoteTrack in the title, link relevant issues and include evidence using this template.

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
Project: VoteTrack
Compiler, platform and revision:
Starting state and sample files:
Exact input sequence:
Expected result:
Actual result and error text:
Reproduction frequency:
```

### Feature request template

```md
Project: VoteTrack
User need:
Example interaction:
Expected behavior and boundary cases:
Impact on existing records or files:
Suggested verification:
```

## Community guidelines

Welcome new contributors. Explain feedback with examples, credit prior work and discuss disagreements respectfully. Protect personal information in sample records, terminal logs and issue reports.
