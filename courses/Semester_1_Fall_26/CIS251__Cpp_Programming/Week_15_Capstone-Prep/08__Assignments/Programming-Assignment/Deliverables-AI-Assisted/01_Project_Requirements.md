# 📋 Project Requirements


- **Course:** CIS-251 — C++ Programming | Warren | Fall 2026
- **Assignment:** Week 15 — Capstone Preparation: Architecture, Integration, Documentation, and Demonstration
- **Author:** Eric L. Hepperle
- **Program:** Simple Election Simulator
- **Updated:** 2026-11-30, 7:37 PM CST


***

## 📌 Document Purpose

This document states what the Simple Election Simulator must do: the problem, the rules, the inputs and outputs, the stored data, and the error cases. It follows the Week 15 tutor's first step, which is to list requirements before writing code. Every other document in this set traces back to the rule IDs here.


## 🎯 1. Problem

A small election office needs a console program. Each registered voter votes once for one of two parties, Elves or Dwarves. Voters never see counts. When the voter total is reached, the program declares a winner. Doing this by hand makes duplicate votes and counting errors easy to miss.

## 📏 2. Rules

| ID | Rule | Valid example | Invalid example |
|---|---|---|---|
| R1 | One vote per person. `fullName` is matched case-insensitively. | First run: "Abe Vagoda" | Later run: "ABE vagoda" |
| R2 | The name is captured as two separate strings, `firstName` and `lastName`. Each part has at least 2 characters, no spaces, and no `\|`. The joined `fullName` (`firstName + " " + lastName`) is at most `MAX_NAME_LEN` (250) characters. | "Abe", "Vagoda" | "", "A", "Abe Manley", "Va\|goda" |
| R3 | The ballot choice is exactly one character, A or B, in either case. | "a", "B" | "C", "", "AB", " A" |
| R4 | Voters never see the registered-voter total or the running vote count. | n/a | n/a |
| R5 | A vote counts only if its line is written to the data file. | Write succeeds | Write fails, vote not counted |
| R6 | If Elves have more votes than Dwarves, Elves win. If Dwarves have more, Dwarves win. On a tie, the party of the second-to-last voter (ordered by epoch) wins. | Elves 3, Dwarves 1: Elves win | n/a |
| R7 | After `MAX_TRIES` (4) failed attempts at the name or the choice, lock the user out and change no files. | Valid on try 4 | 4 invalid tries |

**R6 worked example.** Votes in epoch order: Elves, Dwarves, Dwarves, Elves. The count is 2–2. The second-to-last voter (vote 3) is a Dwarf, so Dwarves win.

## 📥 3. Inputs

- First name, one line, read with `getline`.
- Last name, one line, read with `getline`.
- Ballot choice, one line, read with `getline`.
- The existing data file `votes_recorded.txt`.

## 📤 4. Outputs

- Start and end banners.
- A message for each invalid name or choice.
- A duplicate-voter rejection message.
- "Vote recorded!" after a successful save.
- When the voter total is reached: the winner announcement and a results file.

## 🗃️ 5. Data to Store

Each vote stores: date string, time string, epoch, full name, party. The tries counter, the ballot character, and percentages are not stored. Layout is in `04_File_Persistence_Plan.md`.

## 🧱 6. Classes and Operations

- One class, `User`, with private state, a constructor, getters, and methods that protect its invariant.
- A `vector<User> users` holds the voters already on file.
- Operations: read a line, validate a name part, load users, check for a duplicate, show the menu, cast a vote, record a vote, count votes, declare a winner, and later sort users by epoch.

## 🚦 7. File Behavior and Error Cases

| Case | Required behavior |
|---|---|
| Missing data file | Treated as an empty list (first run) |
| Malformed record | Reject the whole file, show an error, accept no vote |
| Unwritable file | Show an error, vote not counted |
| Invalid name or choice | Message, counts as one attempt |
| Input stream ends (no more input) | `readLine` returns `false`, program shows an error and ends |
| Results file already exists | Do not overwrite |

## 🧮 8. Techniques and Weeks

| Requirement | C++ technique | Week |
|---|---|---|
| Retry loops, branches | `if/else`, `while` | 3–4 |
| Validation, joining names | functions, `string` | 5–7 |
| Read-only and in-out parameters | `const&`, `&` | 5–7 |
| Voter record | class, private data, constructor | 8 |
| Persistence | `fstream`, `sstream` | 12–13 |
| Collection, search, count, sort | `vector`, `<algorithm>` | 12–13 |

STL and `<algorithm>` are allowed for this assignment, and `<sstream>` is planned for splitting file lines. No GUI, database, or network API is used. No runtime API calls; no key required.

## ✅ 9. Success Criteria

- Every invalid name or choice is rejected with a message and no crash.
- Every duplicate voter is rejected.
- Elf votes plus Dwarf votes equals the number of lines in the data file.
- Missing, malformed, or unwritable files give a message, not a crash.
- The winner follows R6 in every case.

## 🧷 10. Decisions Applied

| Decision | Result |
|---|---|
| Name capture | Two `getline` strings, joined into `fullName` |
| Identifier names | The skeleton's names are authoritative (`VOTER_BASE_TTL`, `votes_recorded.txt`, `"Elves"`, `"Dwarves"`, `users`, `alreadyVoted`) |
| Tie rule | Second-to-last voter's party wins |
| Winner rule | Elves win when `elves > dwarves` |
| Sorting by epoch | Added later, as a separate function |
