# 🧪 Test Plan


- **Course:** CIS-251 — C++ Programming | Warren | Fall 2026
- **Assignment:** Week 15 — Capstone Preparation: Architecture, Integration, Documentation, and Demonstration
- **Author:** Eric L. Hepperle
- **Program:** Simple Election Simulator
- **Updated:** 2026-11-30, 8:38 PM CST


***

## 📌 Document Purpose

This document explains how the program is tested: the method, the build command, which tests cover which rules, and which tests can run against the current skeleton. The runnable rows are in `08_Test_Table.md`. Expected results are predicted before running, and observed results are recorded afterward.


## 🎯 1. Goals

- Prove each rule R1–R7 with at least one test.
- Cover normal, boundary, invalid, empty-data, missing-file, and repeated-operation cases.
- Show that failed operations leave files unchanged.

## 🧰 2. Method

1. Predict the expected output by hand, before running.
2. Use copies of sample files with fictional names only.
3. Run one scenario per test. One run reads one name and one choice.
4. Record the actual result and mark pass or fail. After a fix, re-run the failed test, then all earlier tests.

## 🔨 3. Build Command

```text
g++ -std=c++17 -Wall -Wextra -pedantic election_skeleton.cpp -o election
```

The skeleton produces only "unused parameter" warnings, which come from stub functions. They disappear as the stubs are written.

## ✅ 4. What Can Be Tested Today

The current skeleton supports 10 tests: **T01–T10**. They cover the program flow, the name join, valid choices `a` and `B`, and four invalid-choice cases (`C`, `AB`, empty, ` A`). They also cover clean exits when input ends early. All 10 pass.

The other 19 tests (T11–T29) fail on purpose, because the code they test is still a stub or not yet written. Nothing needs to be skipped, because each one has an increment that makes it pass.

## 🔨 5. Increment-to-Test Map

| Step | Add | Tests that should flip to Pass |
|---|---|---|
| 1 | Skeleton compiles (done) | T01–T10 already pass |
| 2 | `isValidName` rules and the `MAX_NAME_LEN` check | T11–T15 |
| 3 | `castVote` stamps `alreadyVoted`, epoch, date, time | none new, T03–T04 still pass |
| 4 | `splitString`, `joinStrings`, `recordVote` | T20, T24 |
| 5 | `loadUsers`, `hasVoted` | T16, T25 |
| 6 | `getTotalVotes` | T21, T22, T23 |
| 7 | `sortUsersByEpoch`, `declareWinner`, results file | T26–T29 |
| 8 | Retry loops with `MAX_TRIES` | T17, T18, T19 |

## 📊 6. Coverage Map

| Rule / area | Tests |
|---|---|
| Program flow, banners, menu | T01 |
| R1 duplicates | T16, T25 |
| R2 names | T02, T11–T15 |
| R3 choice | T03–T08 |
| R5 saving | T20, T24 |
| R6 winner and tie | T26–T29 |
| R7 lockout | T17–T19 |
| Missing or malformed file, counting | T21, T22, T23 |
| Input ends early | T09, T10 |

## 🧱 7. Test Categories

| Category | Tests |
|---|---|
| Normal | T01–T04 |
| Boundary | T12, T15, T18 |
| Invalid input | T05–T08, T11, T13, T14 |
| Empty or ended input | T09, T10 |
| Missing or malformed file | T21, T23 |
| Repeated operation | T16, T25 |

## 🔍 8. Required Extras

- One hand trace. A starter is in `02_Pseudocode.md`.
- AI-suggested tests must be judged by you, and their results must be observed by you.
