# 📋 Initial Design and Planning

- **Course:** CIS-251 — C++ Programming | Warren | Fall 2026
- **Assignment:** Week 15 — Capstone Preparation: Architecture, Integration, Documentation, and Demonstration
- **Author:** Eric L. Hepperle
- **Program:** Simple Election Simulator

***

> NOTE: The file documents my original thoughts on how to structure this program. Changes are documented in the **[Incremental Development Log](./03__incremental-development-log.md)**

## 🎯 Purpose and Rationale

I chose an Election Simulator for the Week 15 capstone preparation. It lets me use most of what I learned this semester in one small program:

- Structs and classes
- Vectors
- Text-file input and output
- Search algorithms
- Functions
- Input validation and defensive guard clauses

Voting also has clear rules, such as one vote per person and a fixed winner format, so the rules are easy to write down and test. The goal is a console program I can fully explain, not a large one.

## ✏️ Design Process

I first wrote the pseudocode algorithm by hand with pencil and paper. I sketched the program flow, inputs and outputs, modules, constants, decision trees, and files. I then typed that draft up as the Algorithmic Blueprint.

## 🔄 Program Flow

1. The program shows a welcome banner and asks for the voter's full name (no initials, spaces allowed, 250 characters maximum).
2. It loads `already_voted.txt` into a vector of `User` structs. It then searches the vector with an `<algorithm>` function, case-insensitively, to see whether the name is already there.
3. If the name is found, it displays "Sorry, but our records show you have already voted" and ends. Otherwise it shows a ballot with two choices: A) Elvis Everton (Elf) or B) Denny Dwarfman (Dwarf).
4. `recordVote(user)` appends the name to the chosen party's vote file (`votes_for_elves.txt` or `votes_for_dwarves.txt`) and to `already_voted.txt`. If it succeeds, the program thanks the voter and ends.
5. After each vote, if `REGISTERED_VOTERS_TTL` equals the number of recorded voters, the election ends. `declareWinner()` writes the winner and the statistics to `election_results.txt`, and `reportResults()` reads that file back and displays it.

## 📥📤 Inputs and Outputs

### ⌨️ Console Inputs

| Input | Rules |
|---|---|
| Voter full name | No initials, spaces allowed, 250 characters maximum |
| Ballot choice | `A` (Elf) or `B` (Dwarf) |

### 🖥️ Console Outputs

| Output | Content |
|---|---|
| Welcome banner and name prompt | Greeting and request for full name |
| "Already voted" rejection | "Sorry, but our records show you have already voted" |
| Ballot menu | A) Elvis Everton (Elf), B) Denny Dwarfman (Dwarf) |
| Thank-you message | Shown after a successful `recordVote(user)` |
| Election results display | Contents of `election_results.txt`, shown after the final vote |
| End-of-program message | Shown when the program ends |

### 📁 Files

| File | Direction | Content |
|---|---|---|
| `already_voted.txt` | Read and append | Loaded into a vector of `User` structs to check for repeat voters. A voter's name is appended after every vote. |
| `votes_for_elves.txt` | Append | Voter name for each Elf vote |
| `votes_for_dwarves.txt` | Append | Voter name for each Dwarf vote |
| `election_results.txt` | Write, then read | Winner, vote counts, two-decimal percentages, and the cheat-code note when it applies. Read back by `reportResults()`. |
| Fraud log (optional) | Append | Name and `<ctime>` timestamp on the 3rd repeat attempt |

### 🔒 Constants

| Constant | Type | Purpose |
|---|---|---|
| `REGISTERED_VOTERS_TTL` | `const int` | Total registered voters. It triggers the end of the election and stays hidden from users. The value is still to be decided (see Open Questions). |
| Max name length | `const int` (250) | Upper limit for name input validation |
| File names | `const string` | `already_voted.txt`, `votes_for_elves.txt`, `votes_for_dwarves.txt`, `election_results.txt` |
| Party and candidate names | `const string` | Elf and Dwarf, Elvis Everton and Denny Dwarfman |
| Cheat-code name | `const string` | "Rumplestiltskin" |
| Fraud attempt limit (optional) | `const int` (3) | Repeat attempts before the fraud log entry |

### 🧮 Initialized Variables

| Variable | Initial value | Purpose |
|---|---|---|
| `userFullname` | Empty string | Holds the validated name input |
| `alreadyVoted` | Empty `vector<User>` | Filled from `already_voted.txt` |
| `choice` | Empty or unset `char` | Holds the ballot selection |
| Elf and Dwarf vote counts | `0` | Used by `getVotesForParty()` |
| Percentages | `0.0` | Elf and Dwarf shares, shown to 2 decimals |
| Winner | Empty string | Set by `declareWinner()` |
| `recordVote` success flag | `false` | Becomes `true` only if all file writes succeed |

## 🧱 Constraints

This program uses no API keys, paid-tier services, databases, web frameworks, or runtime AI calls. It also avoids raw pointers, manual `new`/`delete`, and templates. It uses only standard C++ and concepts covered in CIS 251. The code will be generated with AI assistance, but I will compile, test, and explain every part of it myself.

## 📐 Design Rules and Decisions

- **Rules:** There is no party affiliation requirement. Each person gets exactly one vote. Every input is validated with guard clauses.
- **Privacy:** Regular users are never shown the registered-voter total or how many people have voted, so nobody can game the outcome.
- **Results file:** `election_results.txt` is treated as read-only once a winner is declared. It holds the winner, the vote counts for each party, and percentages to two decimals.

## ⭐ Special Feature and Optional Scope

- **Cheat code:** If the final voter is named "Rumplestiltskin", the Dwarves win even if the Elves won the count. The program then appends a notice to the results file. It does not append the notice if the Dwarves won fairly.
- **Fraud log (optional):** On a third attempt to vote again under the same name, the program writes the name and a `<ctime>` timestamp to a fraud log. I will drop this feature if it adds too much complexity.

## ❓ Open Questions

- **Voter total:** I want an even voter total so the percentages come out even. That may be impractical, so I need to decide whether to allow odd totals and handle the decimals.

## 🖥️ Expected Output

- **Normal voter:** The voter sees a banner, a name prompt, and either the ballot followed by a thank-you message or an "already voted" rejection.
- **Final voter:** The program writes `election_results.txt` with the winner, the vote counts, the two-decimal percentages, and the cheat-code note when it applies. It then displays those results and an end-of-program message.

***
