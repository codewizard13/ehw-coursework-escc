# ✅ Test Table


- **Course:** CIS-251 — C++ Programming | Warren | Fall 2026
- **Assignment:** Week 15 — Capstone Preparation: Architecture, Integration, Documentation, and Demonstration
- **Author:** Eric L. Hepperle
- **Program:** Simple Election Simulator
- **Updated:** 2026-11-29, 6:25 PM CST


***


> The assignment requires at least five tests with input, expected result, actual result, and pass/fail. This table has 16. Fill **Actual** and **Pass/Fail** only after you run each test. Do not edit Expected after seeing the result.

## 📊 1. Tests

| ID | Rule | Input / action | Expected (predict first) | Actual | Pass/Fail |
|---|---|---|---|---|---|
| T01 | R2 | Name `Abe Vagoda` | Accepted | | |
| T02 | R2 | Name `Abe` | Rejected: one word | | |
| T03 | R2 | Name `Abe Manley Vagoda` | Rejected if two-word rule; accepted if three-word rule ⚠️ | | |
| T04 | R2 | Name of exactly 250 characters, then 251 | Accepted, then rejected | | |
| T05 | R2 | Name containing `|` | Rejected | | |
| T06 | R3 | Choices `a`, `B`, `C`, empty, `AB` | Accepted, accepted, then three rejected | | |
| T07 | R1 | Name already on file, entered in different case | Duplicate rejected | | |
| T08 | R7 | Four invalid names in a row | Lockout, file unchanged | | |
| T09 | R7 | Invalid, invalid, invalid, then valid name | Accepted on try 4 | | |
| T10 | R7 | Four invalid choices in a row | Lockout, no vote saved | | |
| T11 | Files | `votes_recorded.txt` missing | `getTotalVotes` returns 0, first vote saved | | |
| T12 | Files | File with 3 valid lines | `getTotalVotes` returns 3 | | |
| T13 | Files | File with a line of the wrong field count | `getTotalVotes` returns -1, whole file rejected, no vote | | |
| T14 | R5 | Votes file read-only | Error message, vote not counted | | |
| T15 | R6 | Four votes, 2–2 tie | Winner per chosen tie rule ⚠️ (write a worked example) | | |
| T16 | R1 | Vote, close, rerun, same name | Duplicate rejected (persistence) | | |

## 🏁 2. Minimum Set for the Milestone

The milestone needs only five tests. These five work with today's skeleton or the next small increment: **T01, T02, T06, T11, T16**. Add the rest as you build.

## 🧪 3. What Works Today (stubs)

With the current skeleton, `isValidName` always returns `true` and `hasVoted` always returns `false`. So T02, T03, T05, T07, and T16 will **fail** until you write that code. A failing result before the code exists is expected. Record it honestly.

## 🔁 4. Regression Rule

After any fix, re-run the failed test and then all earlier tests. Note the date of each re-run.

## 📎 5. Evidence

For each run, keep a screenshot or pasted terminal text. Use fictional names and copies of sample files only.
