# 🧪 Test Plan


- **Course:** CIS-251 — C++ Programming | Warren | Fall 2026
- **Assignment:** Week 15 — Capstone Preparation: Architecture, Integration, Documentation, and Demonstration
- **Author:** Eric L. Hepperle
- **Program:** Simple Election Simulator
- **Updated:** 2026-11-29, 6:25 PM CST


***


> This document is the strategy. The runnable rows are in `08_Test_Table.md`. Expected results must be predicted before running. Observed results are recorded afterward.

## 🎯 1. Goals

- Prove each rule R1–R7 with at least one test.
- Cover normal, boundary, invalid, empty-data, missing-file, and repeated-operation cases.
- Show that failed operations leave files unchanged.

## 🧰 2. Method

1. Predict the expected output by hand, before running.
2. Use copies of sample files with fictional names only.
3. Run the program and record the actual result.
4. Mark pass or fail. If a test fails, fix the code and re-run it, then re-run earlier tests.

## 🔨 3. Build Command

```text
g++ -std=c++17 -Wall -Wextra -pedantic election_skeleton.cpp -o election
```

Compile with warnings enabled. Fix understandable warnings. The current skeleton has only "unused parameter" warnings, which come from stub functions.

## 📊 4. Coverage Map

| Rule / area | Tests |
|---|---|
| R1 duplicates | T07, T16 |
| R2 names | T01–T05 |
| R3 choice | T06 |
| R5 write failure | T14 |
| R6 tie | T15 |
| R7 lockout | T08–T10 |
| Missing file | T11 |
| Counting | T12 |
| Malformed file | T13 |
| Persistence | T16 |

## 🧱 5. Test Categories

| Category | Examples |
|---|---|
| Normal | Valid name and choice |
| Boundary | Name of exactly 250 and 251 characters, valid on try 4 |
| Invalid | One word, `\|`, "AB", "C", empty input |
| Empty data | No votes yet |
| Missing file | No `votes_recorded.txt` |
| Repeated operation | Same voter twice, many votes in a row |

## 🚪 6. Stages

| Stage | What can be tested |
|---|---|
| Now (skeleton) | Compiles, banners print, flow runs with stubs |
| After validation code | T01–T06 |
| After file code | T07, T11–T14, T16 |
| After winner code | T15 |

## 🔍 7. Required Extras (later)

- One hand trace of a loop iteration or method call. A starter is in `02_Pseudocode.md`.
- AI-suggested tests must be judged by you, and their results must be observed by you.

## ⚠️ 8. Dependencies on Open Decisions

T01–T05 change if the name rule becomes three words. T15 depends on the tie rule. Settle both first.
