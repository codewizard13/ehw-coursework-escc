# 🧭 Pseudocode


- **Course:** CIS-251 — C++ Programming | Warren | Fall 2026
- **Assignment:** Week 15 — Capstone Preparation: Architecture, Integration, Documentation, and Demonstration
- **Author:** Eric L. Hepperle
- **Program:** Simple Election Simulator
- **Updated:** 2026-11-29, 6:25 PM CST


***


> Uses only decisions, loops, functions, strings, references, classes, files, and vectors from Weeks 1–14. Name rule shown as two words (⚠️ open).

## 🔁 1. Main Algorithm

```text
CONSTANTS: VOTER_BASE_TTL = 4, MAX_TRIES = 4, MAX_NAME_LEN = 250
GLOBAL:    votesRecordFilename = "votes_recorded.txt"

START
  displayWelcome()

  fullName = getValidName()            // retry loop, up to MAX_TRIES
  IF fullName is empty THEN            // locked out
      show lockout message
      END (no files changed)

  tell user we are checking their status
  voters = loadVoters(filename)        // vector<User>, by reference
  IF load failed THEN
      show error
      END

  IF hasVoted(voters, fullName) THEN
      show "already voted" message
      END

  currentUser = User(fullName)
  displayMenu()
  choice = getCandidateChoice()        // retry loop, up to MAX_TRIES
  IF choice is invalid THEN
      show lockout message
      END (no files changed)

  IF currentUser.castVote(choice) fails THEN show error, END
  IF currentUser.recordVote(filename) fails THEN
      show "Your vote could not be recorded", END

  IF getTotalVotes(filename) == VOTER_BASE_TTL THEN
      declareWinner()

  displayClose()
END
```

## 🔤 2. isValidName

```text
FUNCTION isValidName(name) RETURNS bool
  IF length(name) > MAX_NAME_LEN THEN RETURN false
  IF name contains '|' THEN RETURN false
  count spaces; IF spaces != 1 THEN RETURN false
  IF name starts or ends with a space THEN RETURN false
  IF either word has fewer than 2 characters THEN RETURN false
  RETURN true
```

## 🔁 3. Retry Loop (used for name and choice)

```text
tries = 0
WHILE tries < MAX_TRIES
    tries = tries + 1
    IF tries == MAX_TRIES THEN warn "last try"
    read input
    IF input is valid THEN RETURN it
    ELSE show specific error
END WHILE
RETURN failure (lockout)
```

## 🗳️ 4. User Methods

```text
castVote(choice):
    IF choice is A or a THEN party = "Elves"
    ELSE IF choice is B or b THEN party = "Dwarves"
    ELSE RETURN false
    alreadyVoted = true
    voteEpoch = current time
    set dateVotedStr and timeVotedStr from epoch
    RETURN true

recordVote(filename):
    open file in append mode
    IF open fails THEN RETURN false
    write one record line
    IF write fails THEN RETURN false
    RETURN true
```

## 📊 5. getTotalVotes and declareWinner

```text
getTotalVotes(filename) RETURNS int
    IF file missing THEN RETURN 0
    IF file unreadable or a line is malformed THEN RETURN -1
    RETURN count of valid lines

declareWinner()
    elves = count lines with party "Elves"
    dwarves = count lines with party "Dwarves"
    IF elves > dwarves THEN winner = Elves
    ELSE IF dwarves > elves THEN winner = Dwarves
    ELSE winner = tie-break rule (⚠️ R6, undecided)
    write results file (do not overwrite an existing one)
```

In `main`, check for `-1` before comparing to `VOTER_BASE_TTL`.

## 🔍 6. Hand Trace (ordinary case)

Input: name "Abe Vagoda", choice "a", file missing.

| Step | State |
|---|---|
| After name | `fullName = "Abe Vagoda"`, tries = 1 |
| After load | `voters` empty |
| After `hasVoted` | false |
| After `castVote('a')` | party = "Elves", alreadyVoted = true |
| After `recordVote` | file has 1 line |
| `getTotalVotes` | 1, not equal to 4, so no winner yet |
