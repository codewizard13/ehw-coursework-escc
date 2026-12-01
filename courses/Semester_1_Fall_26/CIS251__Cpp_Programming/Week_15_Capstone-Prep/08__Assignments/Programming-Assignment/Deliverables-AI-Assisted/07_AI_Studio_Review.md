# 🤖 AI Studio Review


- **Course:** CIS-251 — C++ Programming | Warren | Fall 2026
- **Assignment:** Week 15 — Capstone Preparation: Architecture, Integration, Documentation, and Demonstration
- **Author:** Eric L. Hepperle
- **Program:** Simple Election Simulator
- **Updated:** 2026-11-30, 7:37 PM CST


***

## 📌 Document Purpose

This document records the AI review of the plan and what you accepted, rejected, or revised. The assignment asks for this record, and the Capstone Guide says the decisions must be your own. Run the prompt below in AI Studio, then add its suggestions to the log. Decision columns that hold your statements come from your 2026-11-30 instructions.


## 📝 1. Prompt to Run in AI Studio

```text
Act as a CIS 251 C++ design reviewer. Here is my manually written plan:
[paste 01_Project_Requirements.md, 02_Pseudocode.md, 03_Class_and_Function_Plan.md,
04_File_Persistence_Plan.md, 05_Test_Plan.md].
Review ambiguities, invalid states, and missing boundary cases. Limit
recommendations to course topics: functions, references, arrays/vectors, strings,
classes, file streams, STL algorithms, and basic algorithms. Do not generate code
or replace my design. Return questions and a requirements-to-tests table. I will decide the answers.
```

Save the exact prompt and the response excerpt.

## 📚 2. Suggestions Received and Decisions

| ID | Suggestion | Decision | Reason |
|---|---|---|---|
| S1 | Use `getline` for the name | Revised | You chose two separate `getline` strings, joined into `fullName`, because `getline` is more robust than `cin` if the design changes |
| S2 | Create `User` after name validation | Accepted | You required that the user is created only after `isValidName` is true |
| S3 | `getTotalVotes` returns `int` | Accepted | You made this change |
| S4 | `castVote` returns `false` on bad input | Revised | You chose `true` in both branches after assigning `party`, and `false` at the function close |
| S5 | Read the choice as a one-character string | Applied in v1.03 | Uses `getline`, as you directed for all input. Confirm in your own words |
| S6 | Add `MAX_TRIES`, `MAX_NAME_LEN` | Applied in v1.03 | Needed for R2 and R7. Confirm in your own words |
| S7 | Rename `users` to `voters` | Rejected | You chose the skeleton's names as authoritative |
| S8 | Use `time_t` for `voteEpoch` | Not applied | The skeleton keeps `long`. Confirm or revise |
| S9 | `isValidName` returns an error string | Applied: kept `bool` | See the pros and cons in `03_Class_and_Function_Plan.md`. Confirm in your own words |
| S10 | Ban `\|` in names | Applied | It is the file delimiter |
| S11 | `-1` for a malformed file | Accepted | `main` checks it first. See `02_Pseudocode.md` |
| S12 | Add `loadUsers(const string&, vector<User>&)` | Applied | Called after name validation. Replaces the idea of `mapUsersFromFile` at declaration |
| S13 | Use `find_if` and `transform` for case-insensitive search | Accepted | You approved STL and `<algorithm>` |
| S14 | Use `<sstream>` with `getline` to split lines | Accepted | You approved `<sstream>`. Helper functions chosen |
| S15 | Sort by epoch, then take the second-to-last voter | Accepted | Matches your tie rule. Sort function added later |

Rows marked "Applied" or "Not applied" need one sentence from you stating whether you accept or reject them, and why.

## 🗒️ 3. Log Entry Template (one per significant exchange)

```text
Date / tool / purpose:
Prompt and relevant response excerpt:
My decision: accepted / rejected / revised
Reason grounded in requirements or course concepts:
What I verified and how:
Observed outcome / evidence file:
Change I directed and affected requirement/test:
```

## ✅ 4. Required Result

Keep at least one accepted and one rejected suggestion with reasons. S7 is already a documented rejection. Reject anything that adds an untaught library, framework, or feature.
