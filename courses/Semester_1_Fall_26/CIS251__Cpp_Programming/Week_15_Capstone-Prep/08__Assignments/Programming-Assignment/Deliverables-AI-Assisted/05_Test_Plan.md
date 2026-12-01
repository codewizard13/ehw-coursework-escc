# 🧪 Test Plan


- **Course:** CIS-251 — C++ Programming | Warren | Fall 2026
- **Assignment:** Week 15 — Capstone Preparation: Architecture, Integration, Documentation, and Demonstration
- **Author:** Eric L. Hepperle
- **Program:** Simple Election Simulator
- **Updated:** 2026-11-30, 8:56 PM CST


***

## 📌 Document Purpose

This document explains how the program is tested: the method, the build command, which of the 10 tests cover which rules, and which tests can run against the current skeleton. The runnable rows are in `08_Test_Table.md`. Expected results are predicted before running, and observed results are recorded afterward.


## 🎯 1. Goals

- Cover rules R1, R2, R3, R5, and R6 with the 10 tests. R4 is a display rule that no test needs. R7 is in the backlog until retry loops exist.
- Cover normal, boundary, invalid, empty-input, missing-file, and repeated-operation categories.
- Show that failed operations leave files unchanged.

## 🧰 2. Method

1. Predict the expected output by hand, before running.
2. Use copies of sample files with fictional names only.
3. Run one scenario per test. One run reads one name and one choice.
4. Give every test a unique input sequence and starting state. Merge duplicates.
5. Record the actual result and mark pass or fail. After a fix, re-run the failed test, then all earlier tests.

## 🔨 3. Build Command

```text
g++ -std=c++17 -Wall -Wextra -pedantic election_skeleton.cpp -o election
```

The skeleton produces only "unused parameter" warnings, which come from stub functions. They disappear as the stubs are written.

## ✅ 4. What Can Be Tested Today

The current skeleton supports 5 of the 10 tests, **T01–T05**, and all 5 pass. They cover the program flow and name join (T01), a valid lowercase choice (T02), an invalid letter (T03), a two-character entry (T04), and input ending early (T05).

T06–T10 fail on purpose, because the code they test is still a stub or not yet written. Each has an increment that makes it pass.

## 🔨 5. Increment-to-Test Map

| Step | Add | Tests that should flip to Pass |
|---|---|---|
| 1 | Skeleton compiles (done) | T01–T05 already pass |
| 2 | `isValidName` rules and the `MAX_NAME_LEN` check | T06, T07 |
| 3 | `castVote` stamps `alreadyVoted`, epoch, date, time | none new, T01–T02 still pass |
| 4 | `splitString`, `joinStrings`, `recordVote` | T08 |
| 5 | `loadUsers`, `hasVoted` | T09 |
| 6 | `getTotalVotes` | supports T08, T10 |
| 7 | `sortUsersByEpoch`, `declareWinner`, results file | T10 |
| 8 | Retry loops with `MAX_TRIES` | backlog tests for R7 |

## 📊 6. Coverage Map

| Rule / area | Tests |
|---|---|
| Program flow, banners, menu | T01 |
| R1 duplicates, persistence | T09 |
| R2 names | T01, T06, T07 |
| R3 choice | T02, T03, T04 |
| R5 saving, missing file | T08 |
| R6 winner and tie | T10 |
| Input ends early | T05 |

## 🧱 7. Test Categories

| Category | Tests |
|---|---|
| Normal | T01, T02, T10 |
| Invalid | T03, T06 |
| Boundary | T04, T07 |
| Empty input | T05 |
| Missing file | T08 |
| Repeated operation | T09 |

## 🔍 8. Required Extras

- One hand trace. A starter is in `02_Pseudocode.md`.
- AI-suggested tests must be judged by you, and their results must be observed by you.
