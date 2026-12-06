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
| `VOTER_BASE_TOTAL` | `const int` | `4` | Runs `declareWinner()` after the fourth valid vote | ✅ |
| `MAX_TRIES` | `const int` | `4` | Reserved retry limit | ✅ declared; retry loops 🔧 |
| `MAX_NAME_LENGTH` | `const int` | `250` | Maximum length allowed for one name part | ✅ declared; validation 🔧 |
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

`displayWelcome()` opens every program run:

```sh
******** START PROGRAM *************
                Welcome!
     Election Simulator is ready.
```

This layout separates the start ornament from the welcome text. It is
self-documenting, easy to scan, and does not reveal vote totals.

### 🧩 Name Entry

#### First Name

`readLine()` prints the prompt and leaves the cursor on the same line:

```sh
Please enter your first name: [Jane]
```

#### Last Name

```sh
Please enter your last name: [Doe]
```

The brackets above indicate an example user entry. They are not printed.

#### Invalid Name

Invalid input for either name part is reported as:

```sh

!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
!  INVALID NAME ENTERED  !
!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
Name must be at least 2 characters,
contain no spaces or "|",
and be 250 characters or fewer.
Error: the name is not valid
```

`isValidName()` validates one name part. The general error text also remains
available if a simpler message is preferred.

#### Input Ended

If either prompt cannot read a line:

```sh

!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
!     INPUT UNAVAILABLE     !
!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
Error: could not read your name
```

### 🧩 Status-Check Message

After the name is valid and before the file is loaded:

```sh
Thank you Jane Doe. Please wait while we check your status...

```

The name shown here is an example.

### 🧩 Voter-Record File Status

#### Load Error

```sh

!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
!  VOTER RECORD FILE ERROR  !
!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
Error: could not read the voter records
```

This may mean the file is unreadable or malformed. A missing file is treated as
an empty first-run list; it is not an error.

#### Duplicate Voter

```sh

****************************
*  DUPLICATE VOTE CHECK  *
****************************
Sorry, our records show you've already voted.
```

The duplicate check is case-insensitive. The program ends without recording
another vote.

### 🧩 Ballot Menu

`displayMenu()` should clearly separate the menu ornament from the choices:

```sh

******** MENU **********************
Please choose a party:

A) Elves
B) Dwarves

-------------------------------
```

### 🧩 Ballot-Choice Prompt

```sh
Enter A or B: [A]
```

The brackets indicate example input. The actual choice must contain exactly
one character.

#### Invalid Ballot Choice

```sh

!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
!  INVALID BALLOT CHOICE  !
!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
Error: vote choice must be either A or B
```

Shown if input ended, `choiceText.size() != 1`, or `castVote()` rejects the
character.

### 🧩 Successful Vote Record

The current skeleton prints:

```sh
Vote recorded to votes_recorded.txt!
```

The final implementation appends exactly one pipe-delimited record:

```sh
date|time|epoch|name|party
```

Example saved line:

```sh
Saturday, December 6, 2026|6:53 AM|1765032781|Jane Doe|Elves
```

For user feedback, a successful write may use a complete status block:

```sh

****************************
*    VOTE RECORD SAVED    *
****************************
Thank you, Jane Doe. Your vote has been recorded.
```

Names and status text are examples. The current source prints only the
`Vote recorded to ...!` message and should be expanded consistently after the
file-writing code is implemented.

#### Vote-Write Error

```sh

!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
!    VOTE RECORD FAILED    !
!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
Your vote could not be recorded.
```

No count is changed after this error.

### 🧩 Vote-Count Status

#### Damaged or Unreadable Records

```sh

!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
!   VOTE COUNT UNAVAILABLE !
!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
Error: the voter records are damaged
```

This is shown when `getTotalVotes()` returns `-1`.

#### Count Placeholder

```sh
Getting total votes code goes here ...
```

This placeholder must be removed once the function counts valid lines.

### 🧩 Winner Declaration

`declareWinner()` is a stub. The active blueprint has no candidate names,
percentages, or result file, so the winner display should stay focused on the
party and election decision.

#### Elves Win

```sh

    ****************************
    *       ELECTION OVER      *
    ****************************
      
    The Elves are the winners!

    Congratulations to the Elves!
    ----------------------------
```

#### Dwarves Win

```sh

    ****************************
    *       ELECTION OVER      *
    ****************************

    The Dwarves are the winners!

    Congratulations to the Dwarves!
    ----------------------------
```

#### Tie-Break Result

The tie still uses the party of the second-to-last voter:

```sh

    ****************************
    *        TIE-BREAK         *
    ****************************

    Second-to-last voter: [Dwarves]
    Opposite party wins: [Elves]

    The Elves are the winners!
    ----------------------------
```

The bracketed values are implementation placeholders, not printed brackets.
Vote totals and registered-voter totals should remain hidden from regular
voters unless the project requirements are explicitly expanded.

### 🧩 End Banner

`displayClose()` closes every successful or threshold-ending run:

```sh

******** END PROGRAM ***************
      Thank you for voting.
*******************************
```

No totals are displayed here.

Source: `displayClose()`.

---

## 🏆 7. Winner and Tie Plan

After `getTotalVotes()` reaches `VOTER_BASE_TOTAL`, `declareWinner()` should:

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
