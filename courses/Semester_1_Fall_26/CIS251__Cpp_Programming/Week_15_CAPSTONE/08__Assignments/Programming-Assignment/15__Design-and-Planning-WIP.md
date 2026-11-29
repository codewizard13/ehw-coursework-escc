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

1. The program shows a welcome banner and asks for the voter's full name: exactly three words (first, middle, last), no initials, no pipe character, 250 characters maximum. The voter gets 4 tries (3 retries), with a warning before the last one.
2. It loads `already_voted.txt` into a vector of `User` objects. It then searches the vector with an `<algorithm>` function, case-insensitively, to see whether the name is already there.
3. If the name is found, it displays "Sorry, but our records show you have already voted" and ends. Otherwise it shows a ballot with two choices: A) Elvis Everton (Elf) or B) Denny Dwarfman (Dwarf).
4. `recordVote(user)` appends one line to `already_voted.txt`: `Date | Time | Epoch | Full Name | Party`. If it succeeds, the program thanks the voter and ends.
5. After each vote, if `REGISTERED_VOTERS_TTL` equals the number of recorded voters, the election ends. `declareWinner()` writes the winner and the statistics to `election_results.txt`, and `reportResults()` reads that file back and displays it.

## 📥📤 Inputs and Outputs

### ⌨️ Console Inputs

| Input | Rules |
|---|---|
| Voter full name | Exactly 3 words, each at least 2 characters, no pipe character, 250 characters maximum |
| Ballot choice | `A` (Elf) or `B` (Dwarf), either case |

### 🖥️ Console Outputs

| Output | Content |
|---|---|
| Welcome banner and name prompt | Greeting and request for full name |
| Validation messages | Specific reason a name or choice was rejected, plus the last-try warning |
| "Already voted" rejection | "Sorry, but our records show you have already voted" |
| Ballot menu | A) Elvis Everton (Elf), B) Denny Dwarfman (Dwarf) |
| Thank-you message | Shown after a successful `recordVote(user)` |
| Election results display | Contents of `election_results.txt`, shown after the final vote |
| End-of-program message | Shown when the program ends |

### 📁 Files

| File | Direction | Content |
|---|---|---|
| `already_voted.txt` | Read and append | One line per vote: `Date | Time | Epoch | Full Name | Party`. It is the single source of truth for duplicate checks, vote counts, and the last voter. |
| `election_results.txt` | Write once, then read | Winner, winner message, vote counts, and two-decimal percentages. Read back by `reportResults()`. |

### 🔒 Constants

| Constant | Type | Purpose |
|---|---|---|
| `REGISTERED_VOTERS_TTL` | `const int` (4) | Total registered voters. It triggers the end of the election and stays hidden from users. 4 is the starting value for testing. |
| Max name length | `const int` (250) | Upper limit for name input validation |
| `MAX_TRIES` | `const int` (4) | First try plus 3 retries |
| File names | `const string` | `already_voted.txt`, `election_results.txt` |
| Delimiter | `const string` | `" | "` |
| Party and candidate names | `const string` | Elf and Dwarf, Elvis Everton and Denny Dwarfman |

### 🧮 Initialized Variables

| Variable | Initial value | Purpose |
|---|---|---|
| `userFullname` | Empty string | Holds the validated name input |
| `alreadyVoted` | Empty `vector<User>` | Filled from `already_voted.txt` |
| `choice` | Empty or unset `char` | Holds the ballot selection |
| `tries` | `0` | Counts failed attempts |
| Elf and Dwarf vote counts | `0` | Counted from the vector with `count_if` |
| Percentages | `0.0` | Elf and Dwarf shares, shown to 2 decimals |
| Winner | Empty string | Set by `declareWinner()` |
| `recordVote` success flag | `false` | Becomes `true` only if the write succeeds |

## 🧱 Constraints

This program uses no API keys, paid-tier services, databases, web frameworks, or runtime AI calls. It also avoids raw pointers, manual `new`/`delete`, and templates. It uses only standard C++ and concepts covered in CIS 251. The code will be generated with AI assistance, but I will compile, test, and explain every part of it myself.

## 📐 Design Rules and Decisions

- **Rules:** There is no party affiliation requirement. Each person gets exactly one vote. Every input is validated with guard clauses.
- **Name rule:** A name is exactly three words. "Abe Vagoda" and "Abe M. Vagoda" are rejected. "Abe Manley Vagoda" is valid.
- **Privacy:** Regular users are never shown the registered-voter total or how many people have voted, so nobody can game the outcome.
- **Single data file:** All vote data lives in `already_voted.txt`, so there is one write per vote and no files that can disagree. The epoch is the authoritative time, and the date and time columns are display copies.
- **Known limitation:** Each name is linked to a party, so the ballot is not secret. The tie rule needs that link.
- **Tie rule:** If both parties have equal votes, the party of the last voter (the line with the largest epoch) loses and the other party wins.
- **Results file:** `election_results.txt` is written once and the program refuses to overwrite it. Standard C++ cannot truly lock a file, so this is a design trade-off, not a guarantee.

## ⭐ Deferred Features

- **Cheat code:** If the final voter is named "Rumplestiltskin", the Dwarves win even if the Elves won the count. The notice is appended only when it changed the outcome.
- **Fraud log:** When a voter is locked out, the program writes the date-time (`dddd, MMMM D, YYYY | h:mm A`) and the full name, separated by `" | "`.
- **`join(delim, vector)` helper:** Add it if it is used in more than one place.

## ❓ Open Questions

- **Date format:** `strftime` zero-pads single-digit days. Decide whether that matters.
- **Lockout logging:** The lockout currently only ends the program. Logging waits for the fraud log.

## 🖥️ Expected Output

- **Normal voter:** The voter sees a banner, a name prompt, and either the ballot followed by a thank-you message or an "already voted" rejection.
- **Final voter:** The program writes `election_results.txt` with the winner, the message "With [WINNING_PARTY_VOTE_TTL] votes ([WINNING_PARTY_VOTES_PERCENT] %) out of [REGISTERED_VOTERS_TTL], the [WINNING_PARTY_NAME_PLURAL] are the winners!", a congratulations line for the winning candidate, the vote counts, and the two-decimal percentages. It then displays those results and an end-of-program message.