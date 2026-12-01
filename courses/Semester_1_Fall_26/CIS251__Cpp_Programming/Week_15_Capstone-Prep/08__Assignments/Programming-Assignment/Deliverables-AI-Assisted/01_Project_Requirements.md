# 📋 Project Requirements


- **Course:** CIS-251 — C++ Programming | Warren | Fall 2026
- **Assignment:** Week 15 — Capstone Preparation: Architecture, Integration, Documentation, and Demonstration
- **Author:** Eric L. Hepperle
- **Program:** Simple Election Simulator
- **Updated:** 2026-11-29, 6:25 PM CST


***


> Source of truth: the compile skeleton (`06_Compile_Skeleton.md`). Items marked ⚠️ are open decisions. Items marked 🔧 are planned but not yet coded.

## 🎯 1. Problem

A small election office needs a console program. Each registered voter votes once for one of two parties (Elves or Dwarves). Counts stay hidden from voters. When the voter total is reached, the program declares a winner. Doing this by hand makes duplicate votes and counting errors easy to miss.

## 📏 2. Rules

| ID | Rule | Valid example | Invalid example |
|---|---|---|---|
| R1 | One vote per person. Names match case-insensitively. | First run: "Abe Vagoda" | Later run: "ABE vagoda" |
| R2 | ⚠️ Name is two words (First Last) separated by one space, at most 250 characters, no `\|`. | "Abe Vagoda" | "Abe", "Abe  Vagoda", a name with `\|` |
| R3 | Ballot choice is exactly A or B, either case. | "a", "B" | "C", "", "AB" |
| R4 | Voters never see registered or voted counts. | n/a | n/a |
| R5 | A vote counts only if its line is written to the data file. | Write succeeds | Write fails, vote not counted |
| R6 | ⚠️ Tie-break (see Open Decisions). | n/a | n/a |
| R7 | 🔧 After `MAX_TRIES` failed attempts at name or choice, lock the user out with no file changes. | Valid on try 4 | 4 invalid tries |

## 📥 3. Inputs

- Full name (text).
- Ballot choice (A or B).
- The existing data file `votes_recorded.txt`.

## 📤 4. Outputs

- Start and end banners.
- A specific error message for each invalid name or choice.
- A duplicate-voter rejection message.
- "Vote recorded!" after a successful save.
- When the voter total is reached: the winner announcement and a results file.

## 🗃️ 5. Data to Store

Each vote stores: date string, time string, epoch, full name, party. Tries, the ballot character, and percentages are not stored. Full layout is in `04_File_Persistence_Plan.md`.

## 🧱 6. Classes and Operations

- One class, `User`, with private state, a constructor, and methods that protect its invariant.
- A `vector<User>` holds the voters already on file.
- Operations: validate name, load voters, check duplicate, show menu, cast vote, record vote, count votes, declare winner.

## 🚦 7. File Behavior and Error Cases

| Case | Required behavior |
|---|---|
| Missing data file | Treat as empty list (first run) |
| Malformed record | Reject the whole file, show an error, accept no vote |
| Unwritable file | Show an error, vote is not counted |
| Invalid name or choice | Specific message, counts as one attempt |
| Stuck `cin` state | Clear and ignore, or read a `string` instead |
| Results file already exists | Do not overwrite |

## 🧮 8. Mapping to Taught Techniques

| Requirement | C++ technique | Week |
|---|---|---|
| Menus, retry loops | `if/else`, `while` | 3–4 |
| Validation, parsing | functions, `string` | 5–7 |
| Pass without copying | `const&`, `&` | 5–7 |
| Voter record | class, private data, constructor | 8 |
| Persistence | `fstream` | 12–13 |
| Collection, search, count | `vector`, `find_if`, `count_if` | 12–13 |

No GUI, database, network API, or other untaught technology is used. No runtime API calls; no key required.

## ✅ 9. Success Criteria

- Every invalid name or choice is rejected with a message and no crash.
- Every duplicate voter is rejected.
- Elf votes plus Dwarf votes equals the number of lines in the data file.
- Missing, malformed, or unwritable files give a message, not a crash.

## ⚠️ 10. Open Decisions

- **Name rule:** two words (skeleton prompt) or three words (Blueprint v1)?
- **Tie rule:** your TODO says the second-to-last voter's party wins. Blueprint v1 says the last voter's party loses. These can disagree. Your TODO also says elves win when `elves < dwarves`, which looks like a typo. Pick one rule and write a worked example.
- **Names to keep:** `VOTER_BASE_TTL`, `votes_recorded.txt`, `"Elves"`, `"Dwarves"` (skeleton) versus the Blueprint v1 names. This set uses the skeleton's.
