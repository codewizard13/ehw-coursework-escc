# ✅ Test Table


- **Course:** CIS-251 — C++ Programming | Warren | Fall 2026
- **Assignment:** Week 15 — Capstone Preparation: Architecture, Integration, Documentation, and Demonstration
- **Author:** Eric L. Hepperle
- **Program:** Simple Election Simulator
- **Updated:** 2026-11-30, 7:37 PM CST


***

## 📌 Document Purpose

This document is the table of test cases for the milestone: input, expected result, actual result, and pass or fail. The assignment requires at least five tests. This table has twenty, so you can run more as you build. Fill the Actual and Pass/Fail columns only after each run.


## 📊 1. Tests

| ID | Rule | Input / action | Expected (predict first) | Actual | Pass/Fail |
|---|---|---|---|---|---|
| T01 | R2 | First `Abe`, last `Vagoda` | Accepted, `fullName` = `Abe Vagoda` | | |
| T02 | R2 | Empty first name, then empty last name | Rejected | | |
| T03 | R2 | First name `A` (1 char) and `Ab` (2 chars) | `A` rejected, `Ab` accepted | | |
| T04 | R2 | First name `Abe Manley` (contains a space) | Rejected | | |
| T05 | R2 | Part containing `|` | Rejected | | |
| T06 | R2 | Joined `fullName` of exactly 250 characters, then 251 | Accepted, then rejected | | |
| T07 | R3 | Choices `a`, `B`, `C`, empty, `AB`, ` A` | `a` and `B` accepted, the other four rejected | | |
| T08 | R1 | Name already on file, entered in a different case | Duplicate rejected | | |
| T09 | R7 | Four invalid names in a row | Lockout, file unchanged | | |
| T10 | R7 | Three invalid names, then a valid name | Accepted on try 4 | | |
| T11 | R7 | Four invalid choices in a row | Lockout, no vote saved | | |
| T12 | Files | `votes_recorded.txt` missing | `getTotalVotes` returns 0, first vote saved | | |
| T13 | Files | File with 3 valid lines | `getTotalVotes` returns 3 | | |
| T14 | Files | File with a line of the wrong field count | `getTotalVotes` returns -1, `loadUsers` returns false, no vote | | |
| T15 | R5 | Votes file read-only | Error message, vote not counted | | |
| T16 | R1 | Vote, close, rerun, same name | Duplicate rejected (persistence) | | |
| T17 | R6 | 4 votes in epoch order: Elves, Dwarves, Dwarves, Elves (2–2) | Dwarves win: vote 3 is second-to-last | | |
| T18 | R6 | Same 2–2 votes, but file lines are out of epoch order | Same winner after sorting by epoch | | |
| T19 | R6 | Elves 3, Dwarves 1 | Elves win (`elves > dwarves`) | | |
| T20 | R6 | Dwarves 3, Elves 1 | Dwarves win | | |

Do not edit the Expected column after seeing a result.

## 🏁 2. Minimum Set for the Milestone

Five tests satisfy the assignment. These five can run against the current skeleton or the next small increment: **T01, T02, T07, T12, T16**. Add the rest as you build.

## 🧪 3. Expected Status With Stubs

In the current skeleton, `isValidName` always returns `true`, `hasVoted` always returns `false`, and `getTotalVotes` returns `0`. Tests T02 to T06, T08, T13, T14, and T16 to T20 will fail until that code exists. T07 already works, because the choice is checked by `main` and `castVote`. Record failures honestly, and re-run after each increment.

## 🔁 4. Regression Rule

After any fix, re-run the failed test and then all earlier tests. Note the date of each re-run.

## 📎 5. Evidence

For each run, keep a screenshot or pasted terminal text. Use fictional names and copies of sample files only.
