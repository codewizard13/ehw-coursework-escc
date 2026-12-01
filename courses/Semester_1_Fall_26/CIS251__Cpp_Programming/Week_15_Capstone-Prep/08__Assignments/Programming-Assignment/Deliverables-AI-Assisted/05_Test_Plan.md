# 🧪 Test Plan


- **Course:** CIS-251 — C++ Programming | Warren | Fall 2026
- **Assignment:** Week 15 — Capstone Preparation: Architecture, Integration, Documentation, and Demonstration
- **Author:** Eric L. Hepperle
- **Program:** Simple Election Simulator
- **Updated:** 2026-11-30, 7:37 PM CST


***

## 📌 Document Purpose

This document explains how the program will be tested: the method, the build command, which tests cover which rules, and in what order. The runnable test rows are in `08_Test_Table.md`. Expected results are predicted before running, and observed results are recorded afterward.


## 🎯 1. Goals

- Prove each rule R1–R7 with at least one test.
- Cover normal, boundary, invalid, empty-data, missing-file, and repeated-operation cases.
- Show that failed operations leave files unchanged.

## 🧰 2. Method

1. Predict the expected output by hand, before running.
2. Use copies of sample files with fictional names only.
3. Run the program and record the actual result.
4. Mark pass or fail. After a fix, re-run the failed test and then all earlier tests.

## 🔨 3. Build Command

```text
g++ -std=c++17 -Wall -Wextra -pedantic election_skeleton.cpp -o election
```

Compile with warnings enabled. The skeleton produces only "unused parameter" warnings, which come from stub functions and disappear as the stubs are written.

## 📊 4. Coverage Map

| Rule / area | Tests |
|---|---|
| R1 duplicates | T07, T16 |
| R2 names | T01–T05 |
| R3 choice | T06 |
| R5 write failure | T14 |
| R6 winner and tie | T15, T17–T19 |
| R7 lockout | T08–T10 |
| Missing file | T11 |
| Counting | T12 |
| Malformed file | T13 |
| Persistence | T16 |

## 🧱 5. Test Categories

| Category | Examples |
|---|---|
| Normal | Valid names and choice |
| Boundary | Full name of exactly 250 and 251 characters, valid on try 4, name part of 1 and 2 characters |
| Invalid | Empty first name, space or `\|` in a part, "AB", "C", empty choice |
| Empty data | No votes yet |
| Missing file | No `votes_recorded.txt` |
| Repeated operation | Same voter twice, several votes in a row |

## 🚪 6. Stages

| Stage | What can be tested |
|---|---|
| Now (skeleton) | Compiles, flow runs with stubs, bad choice rejected |
| After name rules | T01–T05 |
| After choice and `castVote` | T06 |
| After file code | T07, T11–T14, T16 |
| After winner code | T15, T17–T19 |
| After retry loops | T08–T10 |

## 🔍 7. Required Extras

- One hand trace. A starter is in `02_Pseudocode.md`.
- AI-suggested tests must be judged by you, and their results must be observed by you.
