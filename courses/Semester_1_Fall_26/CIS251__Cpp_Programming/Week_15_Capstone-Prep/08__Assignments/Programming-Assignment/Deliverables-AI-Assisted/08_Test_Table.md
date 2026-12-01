# ✅ Test Table


- **Course:** CIS-251 — C++ Programming | Warren | Fall 2026
- **Assignment:** Week 15 — Capstone Preparation: Architecture, Integration, Documentation, and Demonstration
- **Author:** Eric L. Hepperle
- **Program:** Simple Election Simulator
- **Updated:** 2026-11-30, 8:38 PM CST


***

## 📌 Document Purpose

This document is the table of test cases for the milestone: what each test demonstrates, the input, the expected result, the actual result, and pass or fail. The assignment requires at least five tests. The table has 29: 10 that the current skeleton passes, and 19 that fail until later increments add the code. Expected results were predicted from the requirements before running.


## 📊 1. Tests

| ID | Rule | Description | Input / action | Expected (predicted first) | Actual (run 2026-11-30) | Status |
|---|---|---|---|---|---|---|
| T01 | Flow | Shows the program runs start to finish with banners and a menu that lists both parties. | `Abe` / `Vagoda` / `A` | Start banner, menu with A) Elves and B) Dwarves, end banner, exit 0 | Start banner, menu with both parties, "Vote recorded!", end banner, exit 0 | ✅ Pass |
| T02 | R2 | Shows two `getline` strings are joined into one `fullName`. | `Abe` / `Vagoda` / `A` | "Thank you Abe Vagoda." | "Thank you Abe Vagoda." | ✅ Pass |
| T03 | R3 | Shows a lowercase valid choice is accepted. | `Abe` / `Vagoda` / `a` | "Vote recorded!", exit 0 | "Vote recorded!", exit 0 | ✅ Pass |
| T04 | R3 | Shows the other valid choice (B) is accepted. | `Abe` / `Vagoda` / `B` | "Vote recorded!", exit 0 | "Vote recorded!", exit 0 | ✅ Pass |
| T05 | R3 | Shows an invalid letter is rejected and no vote is recorded. | `Abe` / `Vagoda` / `C` | Error message, exit 1, no "Vote recorded!" | "Error: vote choice must be either A or B", exit 1 | ✅ Pass |
| T06 | R3 | Shows a two-character entry is not treated as `A`. This is the case a `char` read would get wrong. | `Abe` / `Vagoda` / `AB` | Error message, exit 1 | Error message, exit 1 | ✅ Pass |
| T07 | R3 | Shows an empty choice line is rejected. | `Abe` / `Vagoda` / (press Enter) | Error message, exit 1 | Error message, exit 1 | ✅ Pass |
| T08 | R3 | Shows whitespace is not trimmed, so a leading space makes the choice invalid. | `Abe` / `Vagoda` / ` A` (space, then A) | Error message, exit 1 | Error message, exit 1 | ✅ Pass |
| T09 | Input | Shows the program ends cleanly when input ends before the name. | No input (Ctrl+D, or Ctrl+Z on Windows) | "Error: could not read your name", exit 1 | "Error: could not read your name", exit 1 | ✅ Pass |
| T10 | Input | Shows the program ends cleanly when input ends before the choice. | `Abe` / `Vagoda`, then end of input | Choice error, exit 1 | "Error: vote choice must be either A or B", exit 1 | ✅ Pass |
| T11 | R2 | Shows an empty name part is rejected. | First name empty, last `Vagoda`, choice `A` | "the name is not valid", exit 1 | Accepted as "Vagoda"; vote recorded | ❌ Fail |
| T12 | R2 | Shows the 2-character minimum is enforced. | First `A`, last `Vagoda`, choice `A` | Rejected | Accepted; vote recorded | ❌ Fail |
| T13 | R2 | Shows a space inside a name part is rejected, so the name stays exactly two words. | First `Abe Manley`, last `Vagoda` | Rejected | Accepted as "Abe Manley Vagoda" | ❌ Fail |
| T14 | R2 | Shows the delimiter `\|` is banned in names. | First `Ab\|e`, last `Vagoda` | Rejected | Accepted; vote recorded | ❌ Fail |
| T15 | R2 | Shows the 250-character full-name limit at the boundary. | `fullName` of exactly 250 characters, then 251 | Accepted, then rejected | No length check exists, so both are accepted | ❌ Fail |
| T16 | R1 | Shows duplicates are matched case-insensitively. | Vote as `Abe Vagoda`, then run again as `ABE VAGODA` | Second run: "already voted", exit 1 | `hasVoted` always returns false, so the second run is accepted | ❌ Fail |
| T17 | R7 | Shows lockout after `MAX_TRIES` bad names. | Four invalid names in a row | Lockout message, no file change | No retry loop; the program exits after the first error | ❌ Fail |
| T18 | R7 | Shows the final try still works. | Three invalid names, then a valid name | Accepted on try 4 | No retry loop; the first error ends the run | ❌ Fail |
| T19 | R7 | Shows lockout after `MAX_TRIES` bad choices. | Valid name, then `C`, `C`, `C`, `C` | Lockout, no vote saved | Exits at the first `C` | ❌ Fail |
| T20 | R5 | Shows a vote is really written to the file. | Valid name and `A`, then open `votes_recorded.txt` | One line: `date\|time\|epoch\|name\|party` | "Vote recorded!" prints, but no file is created | ❌ Fail |
| T21 | Files | Shows a missing file counts as an empty list and the first vote is saved. | Delete `votes_recorded.txt`, vote once | `getTotalVotes` returns 0, vote saved | No file is written | ❌ Fail |
| T22 | Files | Shows counting saved lines. | File with 3 valid lines | `getTotalVotes` returns 3 | Stub returns 0 | ❌ Fail |
| T23 | Files | Shows a malformed file is rejected as a whole. | File with a line that has the wrong number of fields | `getTotalVotes` returns -1, no vote | Stub returns 0 | ❌ Fail |
| T24 | R5 | Shows a failed write is reported and the vote does not count. | Make `votes_recorded.txt` read-only, then vote | "Your vote could not be recorded." | Prints "Vote recorded!"; no write is attempted | ❌ Fail |
| T25 | R1 | Shows saved data survives a restart. | Vote as `Abe Vagoda`, close, rerun, enter the same name | "already voted" | `recordVote` saves nothing and `loadUsers` loads nothing | ❌ Fail |
| T26 | R6 | Shows Elves win when `elves > dwarves`. | File with Elves 3, Dwarves 1, then the 4th vote | Elves announced | `declareWinner` is a stub with no output | ❌ Fail |
| T27 | R6 | Shows Dwarves win when `dwarves > elves`. | File with Dwarves 3, Elves 1, then the 4th vote | Dwarves announced | `declareWinner` is a stub with no output | ❌ Fail |
| T28 | R6 | Shows the tie rule: the second-to-last voter's party wins. | Votes in epoch order: Elves, Dwarves, Dwarves, Elves (2–2) | Dwarves win (vote 3 is second-to-last) | `declareWinner` is a stub with no output | ❌ Fail |
| T29 | R6 | Shows file order does not matter, because users are sorted by epoch first. | Same 2–2 votes with the lines out of epoch order | Same winner as T28 | `sortUsersByEpoch` does not exist yet | ❌ Fail |

## 🏁 2. Recommended Five for the Milestone

Submit these five as your passing evidence. Together they show the flow, the name join, a valid choice, and two different invalid-choice paths.

| Test | What it proves |
|---|---|
| T01 | Banners and menu, full program flow |
| T02 | `firstName` and `lastName` joined into `fullName` |
| T03 | A valid choice is accepted and `castVote` returns `true` |
| T05 | An invalid letter is rejected |
| T06 | A two-character entry is rejected (R3) |

## 🧠 3. Why the Old T07 Was Not Viable

The old T07 listed six choices (`a`, `B`, `C`, empty, `AB`, ` A`) in one row. That cannot work with the current skeleton, for two reasons:

- One run reads exactly one choice. A single test row cannot feed six different choices.
- There is no retry loop yet, so the program exits after the first invalid choice. It would never reach the later entries.

Each choice is now its own test: T03, T04, T05, T06, T07, and T08.

## 🔧 4. What the Failures Mean

The 19 failures are not bugs. They are features that are still stubs (`isValidName`, `loadUsers`, `hasVoted`, `getTotalVotes`, `declareWinner`, file writing) or not yet written (retry loops, `sortUsersByEpoch`). Each should flip to Pass in the increment shown in `05_Test_Plan.md`. When one does, replace the Actual text and the status, and re-run every earlier test.

## ▶️ 5. How to Re-Run

- Compile: `g++ -std=c++17 -Wall -Wextra -pedantic election_skeleton.cpp -o election`.
- Run by hand and type each line, or pipe input on macOS, Linux, or Git Bash, for example `printf 'Abe\nVagoda\nA\n' | ./election`.
- The Actual column was filled from a scripted run on 2026-11-30. Re-run each test on your own machine and keep your own screenshot or pasted terminal text as evidence. Use fictional names only.
