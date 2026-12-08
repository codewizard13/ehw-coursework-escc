<!-- Custom stylesheet -->
<link rel="stylesheet" href="../../_css/main.css">

<!-- Site logo -->
![Site Logo](/_pix/logos/logo-ehw-kb-h32.png)

> [🏚️ README](../../../README.md) | [📁 Courses](../../index.md) | [📚 Vocabulary](../../Vocabulary.md) | [🗓️ Assignments Schedule](../Assignments_Schedule.md) | [🔖 Bookmark](#bookmark)
> 
# 🗳️ Algorithmic Blueprint: Simple Election Simulator

> --- --- ---
> - **Course:** CIS-251 — C++ Programming | Warren | Fall 2026
> - **Assignment:** Week 16 — Capstone: The Object-Oriented Logic & Architecture Challenge
> - **Author:** Eric L. Hepperle
> - **Program:** FINAL-CAPSTONE: Simple Election Simulator
> --- --- ---

## 🎯 Problem Statement

Create a console election program that allows each registered voter to vote once
for Elves or Dwarves. The program must:

- Validate name and ballot input.
- Prevent duplicate voters using a case-insensitive full-name match.
- Record each vote as one line in a file.
- Read and count valid records.
- Declare a winner after the configured voter threshold is reached.
- Display only appropriate status messages to regular voters.

The active implementation source is
`03__Programming-Assmt/100__Election-Sim.cpp`.
The files in `00__wk-15-ref/` are preserved for historical reference and are
not used as the active project source.

---

## 🧱 Constants and Storage

```cpp
string votesRecordFilename = "votes_recorded.txt";
const int VOTER_BASE_TOTAL = 4;
const int MAX_TRIES = 4;
const int MAX_NAME_LENGTH = 250;
vector<User> users;
```

- `VOTER_BASE_TOTAL` determines when `declareWinner()` runs.
- `MAX_TRIES` exists in the source but is not used by the active `main()` flow.
- `MAX_NAME_LENGTH` limits each name part.
- `votesRecordFilename` identifies the only active vote-record file.
- `users` stores loaded `User` records.

Each vote record uses exactly this file format:

```text
date|time|epoch|name|party
```

Example field meanings:

| Field | Meaning |
| --- | --- |
| `date` | Date the vote was cast |
| `time` | Time the vote was cast |
| `epoch` | Numeric record timestamp used by epoch-based logic |
| `name` | Combined first name and last name |
| `party` | `"Elves"` or `"Dwarves"` |

The implementation uses one data file. It does not use separate already-voted,
Elf, Dwarf, last-voter, or election-results files.

---

## ⚖️ Business Rules

1. One full name may vote once.
2. Duplicate matching is case-insensitive.
3. `isValidName()` validates one name part, not the combined full name.
4. A name part must contain at least 2 characters.
5. A name part cannot contain spaces or the `|` character.
6. A name part cannot exceed `MAX_NAME_LENGTH`.
7. A or a selects Elves.
8. B or b selects Dwarves.
9. A missing vote file means the election has no existing votes.
10. Malformed or unreadable records stop the program with an error.
11. A vote counts only after `recordVote()` succeeds.
12. Regular voters do not receive registered-voter or vote totals.
13. The active `main()` reads one name entry and one ballot choice, with no
    retry loops.

---

## 🏛️ Class and Function Roles

| Unit | Role |
| --- | --- |
| `class User` | Stores private full-name and vote-related data. |
| `User(string name)` | Stores the supplied full name. |
| `getFullName()` | Returns the stored full name. |
| `getParty()` | Returns the stored party. |
| `getEpoch()` | Returns the vote epoch. |
| `castVote(char choice)` | Stores Elves or Dwarves and reports whether the choice is valid. |
| `recordVote(string filename)` | Appends one pipe-delimited record to the file. |
| `readLine(prompt, text)` | Prompts and reads one line; reports whether input ended. |
| `isValidName(name)` | Validates one first or last name. |
| `loadUsers(filename, users)` | Loads records into `vector<User>`; missing file means empty. |
| `hasVoted(users, name)` | Uses a case-insensitive search to find a duplicate name. |
| `displayMenu()` | Displays A) Elves and B) Dwarves. |
| `getTotalVotes(filename)` | Returns valid line count, `0` for empty/missing input, or `-1` for damaged input. |
| `declareWinner()` | Determines the winner after the configured total is reached. |
| `displayClose()` | Displays the end-of-program message. |

`User` private fields:

- `fullName`
- `party`
- `alreadyVoted`
- `voteEpoch`
- `dateVotedStr`
- `timeVotedStr`

The constructor does not currently validate a name. Name validation is performed
before construction in `main()` by `isValidName()`.

---

## 🔄 Main Flow

1. Call `displayWelcome()`.
2. Read the first name with `readLine()`.
3. Read the last name with `readLine()`.
4. Stop with an error if either input read fails.
5. Validate the first name with `isValidName()`.
6. Validate the last name with `isValidName()`.
7. Stop with an error if either name is invalid.
8. Set `fullName = firstName + " " + lastName`.
9. Construct `User currentUser(fullName)`.
10. Thank the user and explain that voter status is being checked.
11. Call `loadUsers(votesRecordFilename, users)`.
12. Stop with an error if loading fails.
13. Call `hasVoted(users, fullName)`.
14. Stop and display the duplicate-voter message if a match exists.
15. Call `displayMenu()`.
16. Read one choice line with `readLine()`.
17. Stop if the choice is not exactly one character.
18. Store the character in `voteChoice`.
19. Call `currentUser.castVote(voteChoice)`.
20. Stop with an error if `castVote()` rejects the choice.
21. Call `currentUser.recordVote(votesRecordFilename)`.
22. Stop with an error if the write fails.
23. Call `getTotalVotes(votesRecordFilename)`.
24. Stop with a damaged-record error if the result is `-1`.
25. If the result equals `VOTER_BASE_TOTAL`, call `declareWinner()`.
26. Call `displayClose()`.
27. End the program successfully.

---

## 🧮 Count and Failure Rules

`getTotalVotes()` return meanings:

- `0`: file is missing or empty.
- `-1`: file is unreadable or malformed.
- Any positive result: number of valid vote lines.

When the file is missing or empty, `loadUsers()` can represent the first run
with an empty vector. A malformed line must be handled as an error rather than
treated as a successful vote record.

If `recordVote()` fails, the program does not call `declareWinner()` and does
not count that vote.

---

## 🏆 Winner Logic

After `getTotalVotes()` reports `VOTER_BASE_TOTAL`, call `declareWinner()`.

1. Count Elves and Dwarves from the loaded vote records.
2. Elves win if they have more Elves than Dwarves.
3. Dwarves win if they have more Dwarves than Elves.
4. If the counts tie, find the second-to-last voter by epoch.
5. That voter's party wins the tie.

Epoch and input order are the authoritative inputs for this tie-break rule.

> - **#NOTE:** It is highly unlikely that 2 epochs will be the same, so no comparison beyond that should be necessary to determine which vote was earlier. If we needed to implement that at some point, this is what we'd check: If epochs are equal, use later input order to identify which record is later.


The active source does not implement a `"Rumplestiltskin"` cheat code,
percentages, a results file, or result rereading. These items are not part of
the active blueprint.

---

## ✅ Success Criteria

- Invalid names are rejected without crashing.
- Invalid ballot choices are rejected without crashing.
- Duplicate names are rejected case-insensitively.
- Missing files support an empty first run.
- Malformed files produce an error and stop.
- A failed write does not count as a vote.
- Elves and Dwarves can be counted from the one vote-record file.
- The correct winner is declared at `VOTER_BASE_TOTAL`.
- The active program compiles without warnings.

---

## 🚫 Deferred or Not Implemented

The following items are planned, but deffered unless time permits and considered optional. They not part of the active source and should not be added unless the implementation and blueprint are updated together:

- `"Rumplestiltskin"` cheat code.
- Separate Elf or Dwarf vote files.
- Separate already-voted file.
- `election_results.txt`.
- Percentages or result reporting.
- Automatic name retry loop.
- Automatic ballot retry loop.
- Fraud logging.
- Inheritance or polymorphism.
