# 🧭 Pseudocode


- **Course:** CIS-251 — C++ Programming | Warren | Fall 2026
- **Assignment:** Week 15 — Capstone Preparation: Architecture, Integration, Documentation, and Demonstration
- **Author:** Eric L. Hepperle
- **Program:** Simple Election Simulator
- **Updated:** 2026-11-30, 7:37 PM CST


***

## 📌 Document Purpose

This document gives the step-by-step algorithm for the program in plain language, using only decisions, loops, functions, strings, references, classes, files, vectors, and STL algorithms. It shows the order of processing, where loops repeat, and where the program stops. Compare it to the skeleton in `06_Compile_Skeleton.md`.


## 🔁 1. Main Algorithm

```text
CONSTANTS: VOTER_BASE_TTL = 4, MAX_TRIES = 4, MAX_NAME_LEN = 250
GLOBAL:    votesRecordFilename = "votes_recorded.txt"

START
  displayWelcome()

  readLine("first name", firstName)    // getline, returns false if input ended
  readLine("last name", lastName)
  IF either read failed THEN show error, END

  IF NOT isValidName(firstName) OR NOT isValidName(lastName) THEN
      show error, END                  // later: retry loop, up to MAX_TRIES

  fullName = firstName + " " + lastName
  IF length(fullName) > MAX_NAME_LEN THEN show error, END
  currentUser = User(fullName)         // created only after the name is valid

  tell user we are checking their status
  IF NOT loadUsers(filename, users) THEN show error, END
  IF hasVoted(users, fullName) THEN show "already voted", END

  displayMenu()
  readLine("A or B", choiceText)
  IF read failed OR length(choiceText) != 1 THEN show error, END
  voteChoice = first character of choiceText

  IF NOT currentUser.castVote(voteChoice) THEN show error, END
  IF NOT currentUser.recordVote(filename) THEN
      show "Your vote could not be recorded", END

  totalVotes = getTotalVotes(filename)
  IF totalVotes == -1 THEN show "records damaged", END
  IF totalVotes == VOTER_BASE_TTL THEN declareWinner()

  displayClose()
END
```

## 🔤 2. Reading Input Safely

```text
FUNCTION readLine(prompt, text) RETURNS bool
    print prompt
    IF getline(cin, text) succeeds THEN RETURN true
    RETURN false
```

Every input uses `getline`, so no stray newline stays in the buffer. If `cin >>` is ever mixed in later, call `cin.ignore(...)` after it.

## 🔤 3. isValidName (one name part)

```text
FUNCTION isValidName(name) RETURNS bool
  IF length(name) < 2 THEN RETURN false
  IF length(name) > MAX_NAME_LEN THEN RETURN false
  IF name contains ' ' THEN RETURN false
  IF name contains '|' THEN RETURN false
  RETURN true
```

## 🗳️ 4. User Methods

```text
castVote(choice):
    IF choice is 'A' or 'a' THEN party = "Elves"; RETURN true
    IF choice is 'B' or 'b' THEN party = "Dwarves"; RETURN true
    RETURN false                       // reached only for an invalid choice
    // planned: also set alreadyVoted, voteEpoch, dateVotedStr, timeVotedStr

recordVote(filename):
    open file in append mode
    IF open fails THEN RETURN false
    write one line: date|time|epoch|name|party
    IF write fails THEN RETURN false
    RETURN true
```

## 📂 5. loadUsers, hasVoted, getTotalVotes

```text
loadUsers(filename, users) RETURNS bool
    open file; IF missing THEN RETURN true (users stays empty)
    FOR each line
        parts = split(line, '|')
        IF count(parts) != 5 OR epoch not all digits OR party invalid THEN
            users.clear(); RETURN false
        add a User built from parts to users
    RETURN true

hasVoted(users, name)
    lowerName = lowercase copy of name
    RETURN true IF find_if finds a user whose lowercase name == lowerName

getTotalVotes(filename) RETURNS int
    IF file missing THEN RETURN 0
    IF unreadable or a line is malformed THEN RETURN -1
    RETURN number of valid lines
```

## 🏆 6. declareWinner

```text
elves   = count of users with party "Elves"
dwarves = count of users with party "Dwarves"
IF elves > dwarves THEN winner = "Elves"
ELSE IF dwarves > elves THEN winner = "Dwarves"
ELSE
    sortUsersByEpoch(users)            // later increment
    winner = party of users[size - 2]  // second-to-last voter
write results file (do not overwrite an existing one)
```

## 🧒 7. Why Check for -1 in `main`

`getTotalVotes` returns a number, but `-1` is not a vote count. It is a warning flag that means "the file is broken". In `main`, test for the flag first:

```cpp
int totalVotes = getTotalVotes(votesRecordFilename);
if (totalVotes == -1) { /* show error and stop */ }
if (totalVotes == VOTER_BASE_TTL) { declareWinner(); }
```

If you skip the first test, `-1` is simply not equal to 4. The program quietly skips the winner step and looks fine, while a damaged file goes unnoticed. Worse, later code such as `if (totalVotes < VOTER_BASE_TTL)` would treat `-1` as "not enough votes yet". Checking first makes the error visible and stops bad data from being used.

## 🔍 8. Hand Trace (ordinary case)

Input: first "Abe", last "Vagoda", choice "a", file missing.

| Step | State |
|---|---|
| After both reads | `firstName = "Abe"`, `lastName = "Vagoda"` |
| After join | `fullName = "Abe Vagoda"` |
| After `loadUsers` | `users` empty, returns true |
| After `hasVoted` | false |
| After `castVote('a')` | `party = "Elves"`, returns true |
| After `recordVote` | file has 1 line |
| `getTotalVotes` | 1, not 4, so no winner yet |
