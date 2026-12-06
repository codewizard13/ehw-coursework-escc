<!-- Custom stylesheet -->
<link rel="stylesheet" href="../../_css/main.css">

<!-- Site logo -->
![Site Logo](/_pix/logos/logo-ehw-kb-h32.png)

> [🏚️ README](../../../README.md) | [📁 Courses](../../index.md) | [📚 Vocabulary](../../Vocabulary.md) | [🗓️ Assignments Schedule](../Assignments_Schedule.md) | [🔖 Bookmark](#bookmark)

# 🗳️ Algorithmic Blueprint v1: Simple Election Simulator

> --- --- ---
> - **Course:** CIS-251 — C++ Programming | Warren | Fall 2026
> - **Assignment:** Week 16 — Capstone: The Object-Oriented Logic & Architecture Challenge
> - **Author:** Eric L. Hepperle
> - **Program:** FINAL-CAPSTONE: Simple Election Simulator
> - **Blueprint date:** 2026-12-06
> --- --- ---

## 🎯 Problem Statement

This project models a console election in which a voter chooses Elves or
Dwarves. The program is intended to validate the voter's name and ballot,
prevent a second vote from the same full name, save vote records, count votes,
and decide when to declare a winner. The project files do not identify a
specific real-world organization or explain its current voting process; the
student should add that context in their own words.

## ⚖️ Rules and Decisions

| ID | Rule | Valid example | Invalid example / outcome |
|---|---|---|---|
| R1 | Enter first and last names separately; each part is at least 2 and no more than 250 characters, with no spaces or `\|`. | `Jane`, `Doe` | `J`, `Mary Jane`, or a part longer than 250 characters |
| R2 | A full name may vote only once; duplicate matching is case-insensitive. | First record for `Jane Doe` | `jANE dOE` after `Jane Doe` has voted |
| R3 | `A` or `a` selects Elves; `B` or `b` selects Dwarves. | `a` | `C` or more than one character |
| R4 | A vote is counted only if recording it succeeds. | Successful `recordVote()` | Failed write: stop with an error; do not count the vote |
| R5 | The winner check occurs when the valid vote count equals `VOTER_BASE_TOTAL` (`4`). | Count reaches 4 | Count below 4: no winner check |
| R6 | A missing vote file represents an empty first run; malformed or unreadable records are errors. | Missing file loads no existing voters | Damaged record: report an error rather than accepting it |
| R7 | If the vote count is tied, the party of the second-to-last voter by epoch wins (it is mathematically unlikely that any vote will have the same epoch unless a bot was the one submitting votes, so should we address this??). | A 2–2 tie where the second-to-last voter chose Elves: Elves win. | Declaring the other party the winner would violate this rule. |

The winner implementation is still a stub.

## 🧱 Data Dictionary and Design Choice

A **data dictionary** is a quick reference that explains the data a program
uses. Each row identifies a value's **type**, **valid range or values**,
**purpose**, and whether it is **persistent** (saved beyond the current run).

| Name | Type | Valid range / values | Purpose | Persistent? |
|---|---|---|---|---|
| `firstName`, `lastName` | `string` | Each part: 2–250 characters, no spaces or `\|` | Collect and validate name parts | No |
| `fullName` | `string` | Valid first and last parts joined by one space | Duplicate check and voter identity | Yes, in a vote record |
| `party` | `string` | `"Elves"` or `"Dwarves"` after a valid choice | Stores the voter's selection | Yes, in a vote record |
| `voteEpoch` | `long` | `0` before a vote; timestamp after implementation | Supplies time-order information | Yes, in a vote record |
| `dateVotedStr`, `timeVotedStr` | `string` | Set when a vote is recorded | Human-readable vote time | Yes, in a vote record |
| `users` | `vector<User>` | Loaded vote records | Supports duplicate search and winner counting | No; loaded from file |
| `votesRecordFilename` | `string` | `"votes_recorded.txt"` | Names the vote-record file | The filename is fixed in the program |
| `VOTER_BASE_TOTAL` | `const int` | `4` | Winner-check threshold | No |

The documented design uses one pipe-delimited record per vote:
`ID|date|time|epoch|name|party`. This keeps voter and party data together in
`votes_recorded.txt`; an alternative is separate voter and party files, which
would require keeping records consistent across files. The single-file choice
still requires a policy for malformed lines, duplicate IDs/names, and `|`
characters in fields. Name validation already disallows `|` in each name part.
The source code currently contains TODOs for file parsing and writing, so this
format is a planned design, not verified working behavior.

> - [ ] //TODO: policy for malformed lines, duplicate IDs/names, and | characters in fields

## 🏛️ Class and Function Responsibilities

| Unit | Responsibility |
|---|---|
| `User` | Encapsulates a full name, party, vote flag, epoch, date, and time. |
| `User::castVote(char)` | Accepts A/a or B/b and stores the corresponding party. The source still needs to set vote metadata. |
| `User::recordVote(string)` | Should append one record and report write success or failure; currently a placeholder. |
| `readLine(prompt, text)` | Reads one line and reports whether input ended. |
| `isValidName(name)` | Checks one name part against the stated length and character rules; currently a placeholder. |
| `loadUsers(filename, users)` | Should load records into the vector; a missing file is an empty first run. Currently a placeholder. |
| `hasVoted(users, name)` | Searches for a case-insensitive full-name match; currently a placeholder. |
| `getTotalVotes(filename)` | Should return `0` for missing/empty, `-1` for malformed/unreadable, or the valid record count; currently a placeholder. |
| `declareWinner()` | Should count each party and apply the tie rule selected above; currently a placeholder. |
| `main()` | Coordinates one voter's input, validation, duplicate check, ballot, save, count, and possible winner check. |

**Intended class invariant:** after a vote is accepted, `alreadyVoted` is true,
`party` is either `"Elves"` or `"Dwarves"`, and the vote epoch, date, and time
are set. `castVote()` is the method intended to protect this invariant.

## 🔄 Compact Algorithm

```text
DISPLAY welcome
READ first name and last name once
IF either read fails OR either name part is invalid, report error and stop
JOIN the parts into fullName; CREATE currentUser(fullName)
LOAD vote records into users
IF load fails, report error and stop
IF fullName already appears in users (case-insensitive), report duplicate and stop
DISPLAY the A/B ballot
READ one choice
IF choice is not exactly one character OR castVote rejects it, report error and stop
IF recordVote fails, report error and stop

OPEN the vote-record file for counting
FOR each line until end-of-file
    VALIDATE the record; if malformed, report error and stop
    INCREMENT valid vote count
END FOR
IF count is invalid, report error and stop
IF count equals VOTER_BASE_TOTAL, count parties; if tied, the second-to-last
    voter's party wins (use input order to break equal-epoch ties)
OTHERWISE party with most votes wins
IF WE have a winner, display ELECTION RESULTS MESSAGE
DISPLAY closing message
END
```

The file-reading loop terminates at end-of-file or at the first malformed
record. Name and ballot input are single attempts in the current `main()`; the
declared `MAX_TRIES` constant is intended to be used for retries, but remains unimplemented.

## 🧪 Hand Predictions to Complete Before Testing

These are prompts for the student's own trace, not claimed test observations.

- **Ordinary case:** Trace the first valid voter with a missing vote file.
  Record the expected path through the functions and resulting file line:
  `____________________________________________________________`
- **Boundary/failure case:** Trace a ballot containing `AB` or a failed file
  write. State where execution stops and whether the count changes:
  `____________________________________________________________`

## 📝 Student Design and AI Evidence

Complete these with actual decisions, prompts, responses, and reasoning. Do
not invent past design history, test observations, or AI interactions.

### Design Records

Record at least three decisions using this template:

```text
Decision ID: D__
Problem or ambiguity: ____
Option A / Option B: ____ / ____
My choice and reason: ____
Course concept / week: ____
Risk or trade-off: ____
Test that will prove this decision works: ____
```

### AI Assistance Evidence

- **Significant prompt/response excerpts:** Add at least five genuine excerpts
  and explain what each contributed.
- **Accepted suggestion:** Quote or summarize one actual suggestion and why
  you accepted it: `________________________________________________`
- **Rejected suggestion:** Quote or summarize one actual suggestion and why
  you rejected it: `________________________________________________`
- Independently calculate expected test results; do not ask AI to create
  reflection, decision history, or test observations.

