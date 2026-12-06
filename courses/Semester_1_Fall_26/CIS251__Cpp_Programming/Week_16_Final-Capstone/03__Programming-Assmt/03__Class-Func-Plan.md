<!-- Custom stylesheet -->
<link rel="stylesheet" href="../../_css/main.css">

<!-- Site logo -->
![Site Logo](/_pix/logos/logo-ehw-kb-h32.png)

> [🏚️ README](../../../README.md) | [📁 Courses](../../index.md) | [📚 Vocabulary](../../Vocabulary.md) | [🗓️ Assignments Schedule](../Assignments_Schedule.md) | [🔖 Bookmark](#bookmark)

# 🧱 Class and Function Plan

> --- --- ---
> - **Course:** CIS-251 — C++ Programming | Warren | Fall 2026
> - **Assignment:** Week 16 — Capstone: The Object-Oriented Logic & Architecture Challenge
> - **Author:** Eric L. Hepperle
> - **Program:** FINAL-CAPSTONE: Simple Election Simulator
> --- --- ---

## 📌 Document Purpose

This document lists the constants, global variables, `User` class members,
methods, and global functions in the active Election Simulator skeleton.
It explains each unit's purpose and implementation status and includes example
output formatting in shell-style code blocks.

Status key:

- ✅ present in the current source
- 🔧 planned implementation work
- `TODO` indicates placeholder code that still needs implementation

---

## 🏷️ 1. Constants and Globals

| Name | Kind | Value | Purpose | Status |
|---|---|---|---|---|
| `VOTER_BASE_TTL` | `const int` | `4` | Runs `declareWinner()` after the fourth valid vote | ✅ |
| `MAX_TRIES` | `const int` | `4` | Reserved retry limit | ✅ declared; retry loops 🔧 |
| `MAX_NAME_LEN` | `const int` | `250` | Maximum length allowed for one name part | ✅ declared; validation 🔧 |
| `votesRecordFilename` | `string` | `"votes_recorded.txt"` | Single vote-record file | ✅ |

The registered-voter threshold and vote totals are not displayed to regular
voters.

---

## 🧍 2. Class `User`

### Private Members

| Member | Type | Initial Value | Saved in Vote Record? | Purpose |
|---|---|---|---|---|
| `fullName` | `string` | `""` | Yes | Voter's combined first and last name |
| `party` | `string` | `""` | Yes | `"Elves"` or `"Dwarves"` |
| `alreadyVoted` | `bool` | `false` | No | In-object vote-state flag |
| `voteEpoch` | `long` | `0` | Yes | Numeric vote timestamp |
| `dateVotedStr` | `string` | `""` | Yes | Display copy of the vote date |
| `timeVotedStr` | `string` | `""` | Yes | Display copy of the vote time |

### Public Class Methods

| Method | Signature | Behavior | Status |
|---|---|---|---|
| `User` constructor | `User(string name = "")` | Stores the supplied full name | ✅ |
| `getFullName` | `string getFullName() const` | Returns `fullName` | ✅ |
| `getParty` | `string getParty() const` | Returns `party` | ✅ |
| `getEpoch` | `long getEpoch() const` | Returns `voteEpoch` | ✅ |
| `castVote` | `bool castVote(char choice)` | Sets `"Elves"` for A/a or `"Dwarves"` for B/b | choice rule ✅; timestamp stamping 🔧 |
| `recordVote` | `bool recordVote(string filename)` | Appends one record and reports success or failure | stub ✅; file writing 🔧 |

**Invariant:** after a valid vote, `alreadyVoted` is true, `party` is `"Elves"`
or `"Dwarves"`, and the epoch, date, and time fields are set.

`castVote()` protects this intended invariant. It must set the party and vote
metadata before `recordVote()` writes the file.

---

## 🧩 3. Global Functions

| Function | Signature | Behavior | Status |
|---|---|---|---|
| `main` | `int main()` | Runs the complete election flow | ✅ control flow |
| `displayWelcome` | `void displayWelcome()` | Prints the start banner and welcome | ✅ |
| `readLine` | `bool readLine(const string& prompt, string& text)` | Prints a prompt and reads one line | ✅ |
| `isValidName` | `bool isValidName(const string& name)` | Validates one first or last name | stub ✅; rules 🔧 |
| `loadUsers` | `bool loadUsers(const string& filename, vector<User>& users)` | Fills `users`; missing file means empty | stub ✅; file parsing 🔧 |
| `hasVoted` | `bool hasVoted(const vector<User>& users, string name)` | Searches for a case-insensitive duplicate | stub ✅; search 🔧 |
| `displayMenu` | `void displayMenu()` | Prints A) Elves and B) Dwarves | ✅ |
| `getTotalVotes` | `int getTotalVotes(string filename)` | Returns count, `0`, or `-1` | stub ✅; counting 🔧 |
| `declareWinner` | `bool declareWinner()` | Determines and declares the winner | stub ✅; logic 🔧 |
| `displayClose` | `void displayClose()` | Prints the end banner | ✅ |
| `sortUsersByEpoch` | `void sortUsersByEpoch(vector<User>& users)` | Optional epoch ordering for tie handling | 🔧 future helper |

---

## 🔗 4. Reference Parameters

| Parameter | Direction | Reason |
|---|---|---|
| `const string& prompt` in `readLine` | Read-only | Avoids copying the prompt |
| `string& text` in `readLine` | Output | Receives text read from `getline` |
| `const string& name` in `isValidName` | Read-only | Avoids copying the name |
| `const string& filename` in `loadUsers` | Read-only | Avoids copying the file name |
| `vector<User>& users` in `loadUsers` | Input/output | Fills the caller's vector directly |
| `const vector<User>& users` in `hasVoted` | Read-only | Searches without copying |

Pass by reference is used only where the skeleton expects a caller-side result
or wants to avoid copying a vector or string.

---

## 🧾 5. Sentinel Values

| Location | Sentinel | Meaning |
|---|---|---|
| `getTotalVotes()` | `0` | Missing or empty file |
| `getTotalVotes()` | `-1` | Malformed or unreadable file |
| `voteEpoch` | `0` | No vote timestamp yet |
| `party`, `dateVotedStr`, `timeVotedStr` | `""` | Value not set |
| `alreadyVoted` | `false` | No vote cast |
| `voteChoice` in `main()` | `'\0'` | No choice read |
| `castVote()`, `recordVote()`, `loadUsers()` | `false` | Operation failed |

---

## 🖥️ 6. Console Output Plan

### 🧩 Welcome Banner

Expected output:

```sh

******** START PROGRAM *************
Welcome!
```

Source: `displayWelcome()`.

### 🧩 First-Name Prompt

The prompt is printed without a newline:

```sh
Please enter your first name:
```

Source: `readLine("Please enter your first name: ", firstName)`.

### 🧩 Last-Name Prompt

```sh
Please enter your last name:
```

Source: `readLine("Please enter your last name: ", lastName)`.

### 🧩 Input-End Error

```sh
Error: could not read your name
```

Shown if either name prompt reaches end-of-input.

### 🧩 Invalid-Name Error

```sh
Error: the name is not valid
```

`isValidName()` checks one name part:

- At least 2 characters.
- No spaces.
- No `|` character.
- No more than `MAX_NAME_LEN` characters.

### 🧩 Status-Check Message

For a valid `fullName`, the output is:

```sh
Thank you Jane Doe. Please wait while we check your status...

```

The name shown here is an example.

### 🧩 Voter-Record Load Error

```sh
Error: could not read the voter records
```

Shown if `loadUsers()` returns false.

### 🧩 Duplicate-Voter Error

```sh
Sorry, our records show you've already voted.
```

This case-insensitive duplicate check ends the program without a new vote.

### 🧩 Ballot Menu

```sh

******** MENU **********************
A) Elves
B) Dwarves
```

Source: `displayMenu()`.

### 🧩 Ballot-Choice Prompt

```sh
Enter A or B:
```

The value must contain exactly one character.

### 🧩 Choice Length or Value Error

```sh
Error: vote choice must be either A or B
```

Shown if input ended, `choiceText.size() != 1`, or `castVote()` rejects the
character.

### 🧩 Successful Vote Record

The current skeleton stub prints:

```sh
Vote recorded to votes_recorded.txt!
```

The final implementation should append exactly this pipe-delimited record:

```sh
date|time|epoch|name|party
```

Example:

```sh
Saturday, December 6, 2026|6:53 AM|1765032781|Jane Doe|Elves
```

### 🧩 Vote-Write Error

```sh
Your vote could not be recorded.
```

Shown if `recordVote()` returns false.

### 🧩 Vote-Count Error

```sh
Error: the voter records are damaged
```

Shown if `getTotalVotes()` returns `-1`.

### 🧩 Current Count Placeholder

The unimplemented `getTotalVotes()` currently prints:

```sh
Getting total votes code goes here ...
```

This placeholder must be removed once the function counts valid lines.

### 🧩 Winner Declaration

`declareWinner()` is a stub. Its planned console behavior must be implemented
consistently with the same winner and tie rules used by the Election Simulator.
No final console format is defined in the source, so this plan does not invent
one.

Example winner-state output may use:

```sh
Elves win.
```

or:

```sh
Dwarves win.
```

Those strings are not in the current source and are placeholders for the
implementation decision.

### 🧩 End Banner

```sh

******** END PROGRAM ***************
```

Source: `displayClose()`.

---

## 🏆 7. Winner and Tie Plan

After `getTotalVotes()` reaches `VOTER_BASE_TTL`, `declareWinner()` should:

1. Count Elves and Dwarves from the loaded records.
2. Elves win if they have more votes.
3. Dwarves win if they have more votes.
4. For a tie, find the second-to-last voter by epoch.
5. Make the opposite party the winner.

For a tie, if epochs match, later input order should be treated as later.
The party of the second-to-last voter loses; the other party wins.

The active source does not implement the cheat code, election results file,
or percentage reporting.

---

## 🔨 8. Incremental Build Order

| Step | Add | Verify |
|---|---|---|
| 1 | Keep the source skeleton compiling | Welcome and close banners |
| 2 | Implement `isValidName()` | Name success and invalid-name errors |
| 3 | Implement `castVote()` metadata stamping | A/a and B/b branches |
| 4 | Implement `recordVote()` | Pipe-delimited append and write failure |
| 5 | Implement `loadUsers()` | Missing file and malformed line behavior |
| 6 | Implement `hasVoted()` | Duplicate and nonduplicate names |
| 7 | Implement `getTotalVotes()` | `0`, `-1`, and valid counts |
| 8 | Implement `declareWinner()` | Elves, Dwarves, and tie outcomes |
| 9 | Test the complete path | No crash and no uncounted failed writes |

---

## 🚫 9. Deferred Features

These items are not part of the active source and should not be added unless
the implementation and blueprint are updated together:

- `"Rumplestiltskin"` cheat code.
- Separate Elf or Dwarf vote files.
- Separate already-voted file.
- `election_results.txt`.
- Percentage reporting.
- `reportResults()`.
- Automatic name retry loops.
- Automatic ballot retry loops.
- Fraud logging.
- Inheritance or polymorphism.
