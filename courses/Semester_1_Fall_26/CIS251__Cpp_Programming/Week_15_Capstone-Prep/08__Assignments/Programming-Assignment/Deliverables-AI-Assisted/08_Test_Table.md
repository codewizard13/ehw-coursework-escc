# ✅ Test Table


- **Course:** CIS-251 — C++ Programming | Warren | Fall 2026
- **Assignment:** Week 15 — Capstone Preparation: Architecture, Integration, Documentation, and Demonstration
- **Author:** Eric L. Hepperle
- **Program:** Simple Election Simulator
- **Updated:** 2026-11-30, 8:56 PM CST


***

## 📌 Document Purpose

This document is the table of 10 representative test cases for the milestone: category, what each test demonstrates, the input, the expected result, the actual result, and pass or fail. The assignment requires at least five tests. Five pass against the current skeleton, and five fail until later increments add the code. Expected results were predicted from the requirements before running.


## 📊 1. Tests

| ID | Category | Rule | Description | Input / action | Expected (predicted first) | Actual (run 2026-11-30) | Status |
|---|---|---|---|---|---|---|---|
| T01 | Normal | Flow, R2 | Shows the whole program runs start to finish: banners, menu with both parties, and two `getline` strings joined into one `fullName`. | `Abe` / `Vagoda` / `A` | Start banner, "Thank you Abe Vagoda.", menu with A) Elves and B) Dwarves, "Vote recorded!", end banner, exit 0 | All of the expected output, exit 0 | ✅ Pass |
| T02 | Normal | R3 | Shows a lowercase valid choice is accepted. | `Abe` / `Vagoda` / `a` | "Vote recorded!", exit 0 | "Vote recorded!", exit 0 | ✅ Pass |
| T03 | Invalid | R3 | Shows an invalid letter is rejected and no vote is recorded. | `Abe` / `Vagoda` / `C` | Error message, exit 1, no "Vote recorded!" | "Error: vote choice must be either A or B", exit 1 | ✅ Pass |
| T04 | Boundary | R3 | Shows a two-character entry is not treated as `A`. A `char` read would get this wrong. | `Abe` / `Vagoda` / `AB` | Error message, exit 1 | Error message, exit 1 | ✅ Pass |
| T05 | Empty input | Input | Shows the program ends cleanly when no input is given. | No input (Ctrl+D, or Ctrl+Z on Windows) | "Error: could not read your name", exit 1 | "Error: could not read your name", exit 1 | ✅ Pass |
| T06 | Invalid | R2 | Shows the delimiter `\|` is banned in names, so a saved record always has 5 fields. | `Ab\|e` / `Vagoda` / `A` | Rejected | Accepted; vote recorded | ❌ Fail |
| T07 | Boundary | R2 | Shows the 250-character full-name limit at the boundary. | Names that join to exactly 250 characters, then 251 | Accepted, then rejected | No length check exists, so both are accepted | ❌ Fail |
| T08 | Missing file | R5, Files | Shows a missing file is treated as an empty list and the first vote is saved as one line. | Delete `votes_recorded.txt`. Run `Abe` / `Vagoda` / `A`. Open the file. | One line: `date\|time\|epoch\|name\|party`. `getTotalVotes` returns 1, so no winner | "Vote recorded!" prints, but no file is created | ❌ Fail |
| T09 | Repeated operation | R1 | Shows duplicates are matched case-insensitively, and that saved data survives a restart. | Vote as `Abe` / `Vagoda` / `A`, close, then run again as `ABE` / `VAGODA` | Second run: "already voted", exit 1 | `recordVote` saves nothing and `hasVoted` always returns false, so the second run is accepted | ❌ Fail |
| T10 | Normal | R6 | Shows the tie rule: the second-to-last voter's party wins. | File in epoch order: Elves, Dwarves, Dwarves. Run `Abe` / `Vagoda` / `A` as the 4th vote (2–2). | Dwarves win (vote 3 is second-to-last) | `declareWinner` is a stub with no output | ❌ Fail |

**Uniqueness rule:** no two rows share the same input sequence and starting state. If two tests would, merge them into one row and list everything it demonstrates in the Description.

## 🧭 2. Category Coverage

| Category | Tests |
|---|---|
| Normal | T01, T02, T10 |
| Invalid | T03, T06 |
| Boundary | T04, T07 |
| Empty input | T05 |
| Missing file | T08 |
| Repeated operation | T09 |

## 🏁 3. Milestone Evidence

T01–T05 pass today. They are your five tests for the milestone submission, and they show the flow, a valid vote, an invalid letter, a two-character entry, and input ending early. T06–T10 are written and predicted. They flip to Pass as the code is built.

## 📚 4. Backlog (add later)

These were cut to keep the set small. Each needs its own unique input sequence when you add it.

- Choice variants: `B`, empty line, leading space.
- Name variants: empty first name, a 1-character name part, a space inside a name part.
- Input ending after the name but before the choice.
- Retry and lockout: four bad names, valid on the 4th try, four bad choices (R7).
- Files: a 2-line file counts 3, a malformed line returns -1, a read-only file reports a failed write.
- Winner: Elves 3–1, Dwarves 3–1, and a tie with file lines out of epoch order.

R7 has no test in the 10 until the retry loops exist.

## 🔧 5. What the Failures Mean

The five failures are not bugs. They are features that are still stubs (`isValidName`, `loadUsers`, `hasVoted`, `getTotalVotes`, `declareWinner`, file writing) or not yet written (`sortUsersByEpoch`). Each should flip to Pass in the increment shown in `05_Test_Plan.md`. When one does, replace the Actual text and the status, then re-run every earlier test.

## ▶️ 6. How to Re-Run

- Compile: `g++ -std=c++17 -Wall -Wextra -pedantic election_skeleton.cpp -o election`.
- Run by hand and type each line, or pipe input on macOS, Linux, or Git Bash, for example `printf 'Abe\nVagoda\nA\n' | ./election`.
- The Actual column for T01–T05 was filled from a scripted run on 2026-11-30. Re-run each test on your own machine and keep your own screenshot or pasted terminal text as evidence. Use fictional names only.
