# 🤖 AI Studio Review


- **Course:** CIS-251 — C++ Programming | Warren | Fall 2026
- **Assignment:** Week 15 — Capstone Preparation: Architecture, Integration, Documentation, and Demonstration
- **Author:** Eric L. Hepperle
- **Program:** Simple Election Simulator
- **Updated:** 2026-11-29, 6:25 PM CST


***


> The assignment asks you to use AI Studio to review the plan, then document what you accepted and rejected. The Capstone Guide says not to have AI manufacture your decision history. So the **Decision** column is blank. You fill it in.
>
> The suggestions below came from design reviews in this project's chat, not from AI Studio. Run the review prompt in section 1 in AI Studio, then add its suggestions to the log.

## 📝 1. Prompt to Run in AI Studio

```text
Act as a CIS 251 C++ design reviewer. Here is my manually written plan:
[paste 01_Project_Requirements.md, 02_Pseudocode.md, 03_Class_and_Function_Plan.md,
04_File_Persistence_Plan.md, 05_Test_Plan.md].
Review ambiguities, invalid states, and missing boundary cases. Limit
recommendations to course topics: functions, references, arrays/vectors, strings,
classes, file streams, and basic algorithms. Do not generate code or replace my
design. Return questions and a requirements-to-tests table. I will decide the answers.
```

Save the exact prompt and the response excerpt.

## 📚 2. Suggestions Received So Far

| ID | Suggestion | Reason given | Affects | Decision (you) | Your reason (you) |
|---|---|---|---|---|---|
| S1 | Use `getline` for the name | `cin >>` reads one word | R2, main | | |
| S2 | Create `User` after name validation | Object is built before the name exists | main | | |
| S3 | Return `int` from `getTotalVotes` | `bool == 4` is never true | R5, winner check | **Already applied** | |
| S4 | Return `false` from `castVote` on bad input | Empty party would "succeed" | R3, invariant | | |
| S5 | Read the choice as a `string`, require length 1 | `char` accepts "AB" as A | R3 | | |
| S6 | Add `MAX_TRIES` and `MAX_NAME_LEN` | Rule R7 and R2 need constants | R2, R7 | | |
| S7 | Rename `users` to `voters` | More precise name | Readability | | |
| S8 | Use `time_t` for `voteEpoch` | `<ctime>` defines it | Class | | |
| S9 | Make `isValidName` return an error string | A `bool` can't say which rule failed | R2 | | |
| S10 | Ban `\|` in names | It is the file delimiter | File format | | |
| S11 | Use `return -1` for malformed file in `getTotalVotes` | Separates "empty" from "broken" | Files | | |
| S12 | Add `loadVoters(vector<User>&)` | `users` is never filled | R1 | | |

## 🔍 3. Open Conflicts to Decide

| Conflict | Option A | Option B |
|---|---|---|
| Name rule | Two words | Three words (Blueprint v1) |
| Tie rule | Second-to-last voter's party wins | Last voter's party loses |
| Names | Skeleton names | Blueprint v1 names |

## 🗒️ 4. AI Studio Log Entry Template (one per significant exchange)

```text
Date / tool / purpose:
Prompt and relevant response excerpt:
My decision: accepted / rejected / revised
Reason grounded in requirements or course concepts:
What I verified and how:
Observed outcome / evidence file:
Change I directed and affected requirement/test:
```

## ✅ 5. Required Result

Record at least one accepted and one rejected suggestion with reasons. Reject anything that adds an untaught library, framework, or feature.
