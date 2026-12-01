# 🤖 AI Studio Review


- **Course:** CIS-251 — C++ Programming | Warren | Fall 2026
- **Assignment:** Week 15 — Capstone Preparation: Architecture, Integration, Documentation, and Demonstration
- **Author:** Eric L. Hepperle
- **Program:** Simple Election Simulator
- **Updated:** 2026-11-30, 10:00 PM CST


***

## 📌 Document Purpose

This document records the AI review of the plan and what you accepted, rejected, or revised. The assignment asks for this record, and the Capstone Guide says the decisions must be your own. Section 3 holds the real Google AI Studio review of documents 01–05, split into numbered findings. The "Recommended response" column is a suggestion to judge. The "My decision" column is blank for you to fill in.


## 📝 1. Prompt Used in AI Studio

```text
Act as a CIS 251 C++ design reviewer. My manually written plan consists of the following project docs attached -- use them as the only source of truth:

SOT: 01_Project_Requirements.md, 02_Pseudocode.md, 03_Class_and_Function_Plan.md, 04_File_Persistence_Plan.md, 05_Test_Plan.md

Review ambiguities, invalid states, and missing boundary cases. Limit
recommendations to course topics: functions, references, arrays/vectors, strings,
classes, file streams, STL algorithms, and basic algorithms. Do not generate code
or replace my design. Return questions and a requirements-to-tests table. I will decide the answers.
```

## 🧾 2. Exchange Log Entry

```text
Date / tool / purpose: 2026-11-30 / Google AI Studio / design review of docs 01-05
Prompt and relevant response excerpt: Prompt above. Response returned 18 questions in
    three groups (ambiguities, invalid states, missing boundary cases) plus a
    requirements-to-tests coverage table. No code was generated.
My decision: see section 3 (fill in each row)
Reason grounded in requirements or course concepts: (you write)
What I verified and how: (you write)
Observed outcome / evidence file: (you write)
Change I directed and affected requirement/test: (you write)
```

## 🔎 3. AI Studio Findings

The Group column uses A for ambiguity, I for invalid state, and B for missing boundary case.

| ID | Grp | Finding (short) | Recommended response | My decision |
|---|---|---|---|---|
| F1 | A | Doc 03's build-order table lists old test IDs (T01–T19). Doc 05 now has T01–T10 | Accept. Doc 05 is authoritative. Point 03 section 8 at 05's increment map | |
| F2 | A | `declareWinner()` has no parameters, but needs `users`. In `main`, `users` is loaded before the new vote is saved, so it lacks the 4th vote | Accept. Give it `const vector<User>&` or `vector<User>&`, and `push_back(currentUser)` after `recordVote` succeeds. Real flaw in the pseudocode | |
| F3 | A | `loadUsers` has no way to build a `User` with a saved party, epoch, date, and time | Accept. Add a second constructor that takes all five fields. It must keep the invariant | |
| F4 | A | Does "shared" `MAX_TRIES` mean 4 per loop or 4 total? Do first and last name count as 1 attempt or 2? | Accept as a clarification. 4 tries per loop. A name attempt is one pass through both prompts, so it counts as 1 | |
| F5 | A | `ifstream` cannot tell a missing file from an unreadable one | Accept as a documented limitation. Any open failure on read means "missing, first run". Say so in the file plan | |
| F6 | A | What happens if `election_results.txt` already exists when the 4th vote finishes? | Accept. `declareWinner` returns `false`, the winner is still shown, and `main` prints a notice | |
| F7 | I | If the file already has 4 or more votes, a 5th voter can still vote and the winner check (`== 4`) is skipped | Accept. Before the menu, stop if `users.size() >= VOTER_BASE_TTL`, and use `>=` in the winner check | |
| F8 | I | A tie uses `users[size - 2]`. With fewer than 2 users, that is out of range | Accept. Add a guard: if `users.size() < 2`, report an error | |
| F9 | I | `isValidName` rejects spaces and `\|` but allows tabs and carriage returns | Accept. Reject any character with a value of 32 or less. This needs no new library | |
| F10 | I | `loadUsers` checks 3 things only. Empty fields, empty or overflowing epoch, a bad saved name, and a trailing `\r` or blank line still pass | Partly accept. Add: no empty fields, epoch non-empty, remove a trailing `\r`, skip a trailing blank line. Reject the overflow check, because it needs conversion and exception handling not taught | |
| F11 | I | `castVote` does not check that `fullName` is non-empty | Reject. `main` builds the `User` only after validation. Keep the skeleton simple | |
| F12 | I | R4 says counts stay hidden, but the winner announcement shows final counts | Accept. Reword R4 to "no running or registered counts before the election ends". Final counts may appear in the winner announcement and results file | |
| F13 | B | Name length boundaries need separate tests: part of 1 and 2, full name of 250 and 251 | Accept for the backlog. T07 covers 250 and 251 only | |
| F14 | B | Choice tests are missing for `A`, `B`, `b`, empty, and padded input | Accept for the backlog | |
| F15 | B | No test for a near-match name that is not a duplicate | Accept for the backlog | |
| F16 | B | No tests for a malformed file, an unwritable file, an existing results file, or end of input at the last name or the choice | Accept for the backlog. These match the file-error cases in doc 01 | |
| F17 | B | R6 needs separate tests: Elves majority, Dwarves majority, out-of-order tie, equal-epoch tie | Accept for the backlog. Keep `stable_sort` for equal epochs | |
| F18 | B | R4 has no test | Accept in a small way. Add to T01 the check that no vote total appears in the output | |

Findings F13–F17 are not added to the 10-test set, because you chose to keep it small. They go in the backlog in `08_Test_Table.md`.

## 📚 4. Earlier Suggestions and Decisions (Perplexity AI was the suggester)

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
| S12 | Add `loadUsers(const string&, vector<User>&)` | Applied | Called after name validation |
| S13 | Use `find_if` and `transform` for case-insensitive search | Accepted | You approved STL and `<algorithm>` |
| S14 | Use `<sstream>` with `getline` to split lines | Accepted | You approved `<sstream>` |
| S15 | Sort by epoch, then take the second-to-last voter | Accepted | Matches your tie rule |

Rows marked "Applied" or "Not applied" need one sentence from you stating whether you accept or reject them, and why.

## ✅ 5. Required Result

Keep at least one accepted and one rejected suggestion with reasons. S7 is already a documented rejection, and F11 is a candidate for another. Reject anything that adds an untaught library, framework, or feature.
