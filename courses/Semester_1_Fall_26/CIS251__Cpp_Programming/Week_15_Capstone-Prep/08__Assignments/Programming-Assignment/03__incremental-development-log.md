# 🛠️ Incremental Development Log

## 📘 Assignment Information

- **Course:** CIS-251 — C++ Programming | Warren | Fall 2026
- **Assignment:** Week 15 — Capstone Preparation: Architecture, Integration, Documentation, and Demonstration
- **Author:** Eric L. Hepperle
- **Program:** Simple Election Simulator, v1.01

## 📋 Initial Design and Planning

I chose an Election Simulator to demonstrate what I learned this semester in one small, explainable console program. Registered voters enter a three-word full name (no initials, no pipe character) with four tries, and the program checks it case-insensitively against `already_voted.txt`. Each valid voter picks Elvis Everton (Elf) or Denny Dwarfman (Dwarf), and one line (`Date | Time | Epoch | Full Name | Party`) is appended to that single data file. A `User` class protects the vote data. When the final registered voter votes, `declareWinner()` writes `election_results.txt` and `reportResults()` displays it. A tie goes against the last voter's party. The program uses no API keys or exotic dependencies. The cheat code and fraud log are deferred as [optional features](./12__Optional-Features-Roadmap.md).

Click here to read the [full original design approach](./05__Design-and-Planning-orig.md)

## 🏗️ Incremental Implementation

### 1. Planning and Design Documents

I started with pencil and paper. I sketched a rough pseudocode algorithm and listed the functions, constants, decision trees, error messages, and classes I would need. Once the logic looked mostly sound, I typed my notes into the **[algorithm (rough draft)](./02__Algorithm-ROUGH-DRAFT.md)**.

I then gave that draft to Perplexity and asked it to tighten, structure, and organize it into the **[algorithmic blueprint](./10__Algorithmic-Blueprint.md)**. I told it to ask me about anything unclear. It asked many questions, and I answered them (e.g., clarified that REGISTERED_VOTERS_TTL should initialize at 4).

I used the blueprint as the basis for a new design and planning document. The two design files have different jobs:

- **[Design and Planning (original)](./05__Design-and-Planning-orig.md):** This stays unchanged. It documents my original thinking.
- **[Current design and planning document](./15__Design-and-Planning-WIP.md):** This always reflects the current design and will become the basis for the README.
- **[Incremental development log](./03__incremental-development-log.md):** This file tracks the major changes between phases and my though process.

### 2. Compile Skeleton

I began creating the compile skeleton `.cpp` file incrementally. It contains:

- A file header comment
- These includes: `<iostream>`, `<string>`, `<ctime>`, `<iomanip>`, `<fstream>`, `<vector>`, `<algorithm>`
- `using namespace std;`
- Pre-`main()` TODO placeholders for the `User` class, global variables, constants, and function prototypes
- An empty `int main()` that returns 0

### 3. Welcome and Close Functions

I added `void displayWelcome()` and `void displayClose()`. `main()` calls them in order, and the program prints start and end banners.

**Design decision:** All functions get a prototype before `main()`, and the function bodies go after `main()`.


Here is your log from item 4 on, rewritten. Items 1–3 are unchanged. I kept your voice, fixed the typos, and added the work from this project. Your "Initial Design and Planning" paragraph still describes v1.01 (three-word name, `already_voted.txt`, last voter's party loses a tie). It needs a small update to match the v1.03 decisions in item 10.

***

### 4. 🗳️ Vote Menu, `castVote()`, and `recordVote()`

I assumed the name was valid and the user hadn't voted yet, and added `displayMenu()`, which prints a simple placeholder message. I was unsure how `castVote()` differed from `recordVote()`, so I asked Copilot. It explained that `castVote` stores the vote in the object's properties, while `recordVote` writes it to the file.

I then added `bool castVote()` and `bool recordVote()` to the skeleton. Returning `bool` lets `main()` branch on success or failure.

### 5. 🔄 Reversal: Full Skeleton First

I decided to reverse course. Instead of building strictly one piece at a time, I would rewrite the skeleton as completely as I could from my handwritten notes, and use AI only to check it afterward.

- **Date and time logging:** I looked up how to use `<ctime>` and found this [Kenny Yip Coding video](https://www.youtube.com/watch?v=LhJyQZVDQpQ), which helped.
- **File rename:** I renamed the data file to `votes_recorded.txt` because it describes the contents better.
- #GOTCHA: `User.castVote()` gave the compile error `expected unqualified-id before '.' token`.

![Week 15 incremental dev log - User.castVote() gives error "expected unqualified-id before '.' token" because it expects an instance, not a class name.](wk15_incr-dev-log_01.png)

- #SOLVED: Gemini explained that `User` is a class name, not an object. I created a `currentUser` instance, which fixed it.



### 6. 🔍 Copilot's Skeleton vs. Mine

I had Copilot write its own skeleton and asked Perplexity to compare the two. Copilot's was closer to the blueprint in structure. It had `const&` and `vector<User>&` signatures, a `string isValidName`, and a constructor with getters. It had no retry loops, and it read the ballot into a `char`, which accepts "AB" as A. Mine was empty stubs, but it followed the incremental approach I wanted.

- **Borrowed ideas:** `const&` parameters, `vector<User>&` for loading, and moving `castVote` into `User`.
- **Not borrowed:** I did not copy Copilot's code.

### 7. 🧱 Rebuilt Skeleton and Review

I rebuilt the skeleton with a real `User` class: private fields, a constructor, and `castVote(char)` and `recordVote(string)` as methods. It compiled. I asked Perplexity to review it against the blueprint, and it found problems that would cause wrong behavior once the TODOs were filled in:

- `cin >> fullName` reads only one word.
- `currentUser` was built before the name was entered.
- `getTotalVotes` returned `bool`, so comparing it to `VOTER_BASE_TTL` (4) could never be true.
- `castVote` returned `true` even for bad input.
- `voteEpoch` was uninitialized, and `users` was never loaded from the file.
- A `char` choice accepts "AB" as `A`.

It also flagged names that had drifted from the blueprint, such as `VOTER_BASE_TTL` vs. `REGISTERED_VOTERS_TTL` and `votes_recorded.txt` vs. `already_voted.txt`.

### 8. 📦 Milestone Deliverables Set

I re-read the Week 15 assignment and the Reading-AI-Tutor, then narrowed my scope to the milestone deliverables only. The Tutor says to start with requirements: inputs, outputs, stored data, classes, operations, file behavior, and error cases. Then map each to a technique already taught. I produced eight documents, each with a Document Purpose section:

1. Project Requirements
2. Pseudocode
3. Class and Function Plan
4. File Persistence Plan
5. Test Plan
6. Compile Skeleton
7. AI Studio Review
8. Test Table (20 tests, with Actual and Pass/Fail columns blank until I run them)

I deferred the AI Assistance Log and the compile and run evidence. The NotebookLM explainer and the screen recording belong to the final project, not this milestone.

### 9. ⚖️ Design Decisions (v1.03)

After reviewing the documents, I pushed back and settled these. My skeleton's names are now authoritative, and the old blueprint names are discarded.

- **Name capture:** two separate `getline` strings, `firstName` and `lastName`, joined into `fullName`. `getline` is more robust than `cin` if the design changes later.
- **Tie rule:** the second-to-last voter's party wins. Elves win when `elves > dwarves`. This needs a sort by epoch, which I'll add later.
- **STL, `<algorithm>`, and `<sstream>` are allowed.** I'll use `find_if` for the duplicate check and `istringstream` with `getline` for splitting file lines.
- **File format:** `date|time|epoch|name|party`. `getline` accepts only a single-character delimiter, so I dropped the spaces around `|`.
- **`isValidName` returns `bool`.** It checks one name part. The caller prints one message listing the rules.
- **Load order:** `loadUsers(const string&, vector<User>&)` runs after the name is valid, so a bad name never touches the file. I skipped a "map" step, because a plain loop is clearer.
- **Sentinels:** `getTotalVotes` returns 0 for a missing or empty file and -1 for a damaged one. `main()` checks for -1 before comparing to 4.

### 10. ✅ Skeleton v1.03

I applied the decisions above and the earlier fixes. `castVote` now returns `true` in both branches and `false` at the end. `currentUser` is created only after validation. `getTotalVotes` returns `int`. `voteEpoch`, `dateVotedStr`, and `timeVotedStr` are initialized, and the menu lists both parties. Input goes through a `readLine` helper built on `getline`.

It compiles with `g++ -std=c++17 -Wall -Wextra -pedantic`. The only warnings are unused parameters from the stubs. A smoke run with `Abe`, `Vagoda`, `A` reached the end banner. Entering `AB` as the choice was rejected.

### 11. 🚧 Next Steps

I'll build in small increments, running the matching tests after each one.

1. Name rules in `isValidName`, plus the full-name length check.
2. Stamp `alreadyVoted` and the epoch, date, and time in `castVote`.
3. Write `splitString`, `joinStrings`, and `recordVote`.
4. Write `loadUsers` and `hasVoted`.
5. Write `getTotalVotes`, `sortUsersByEpoch`, and `declareWinner`.
6. Add the `MAX_TRIES` retry loops.

I still need to fill in my own accept/reject reasons in the AI Studio review log and run the AI Studio review prompt.



