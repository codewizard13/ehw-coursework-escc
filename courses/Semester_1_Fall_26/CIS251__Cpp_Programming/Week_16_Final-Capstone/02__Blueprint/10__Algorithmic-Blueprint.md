# Algorithmic Blueprint: Simple Election Simulator

## Source of Truth

The active implementation is
`03__Programming-Assmt/100__Election-Sim.cpp`.

The files under `00__wk-15-ref/` are preserved as historical Week 15
reference material. They are not used as the active source of truth.

## Constants and Storage

- `const int VOTER_BASE_TTL = 4`
- `const int MAX_TRIES = 4`
- `const int MAX_NAME_LEN = 250`
- `string votesRecordFilename = "votes_recorded.txt"`
- `vector<User> users`

The single vote-record file stores each vote on one pipe-delimited line:

`date|time|epoch|name|party`

There are no separate already-voted, party-count, or last-voter files.

## Class and Function Roles

| Unit | Role |
| --- | --- |
| `class User` | Stores `fullName`, `party`, vote state, epoch, date, and time. |
| `User::castVote(char)` | Stores the Elves or Dwarves party for `A`/`a` or `B`/`b`. |
| `User::recordVote(string)` | Appends this user's vote record to the supplied file. |
| `readLine(prompt, text)` | Reads one input line and reports whether input is available. |
| `isValidName(name)` | Validates one first or last name. |
| `loadUsers(filename, users)` | Loads records into the vector; a missing file is empty. |
| `hasVoted(users, name)` | Searches loaded records using a case-insensitive name match. |
| `displayMenu()` | Displays A for Elves and B for Dwarves. |
| `getTotalVotes(filename)` | Counts valid lines; returns `-1` for malformed/unreadable input. |
| `declareWinner()` | Determines the winner after the fourth valid vote. |
| `displayClose()` | Displays the end-of-program message. |

## Main Flow

1. Call `displayWelcome()`.
2. Read the first name and last name with `readLine()`.
3. Validate each name with `isValidName()`. Stop with an error if either is invalid.
4. Join the names as `firstName + " " + lastName`.
5. Construct `User` with the full name.
6. Call `loadUsers(votesRecordFilename, users)`.
7. Treat a missing file as an empty list. Stop with an error for malformed or unreadable records.
8. Call `hasVoted(users, fullName)`. Reject a case-insensitive duplicate and stop.
9. Call `displayMenu()`.
10. Read one choice with `readLine()`. It must contain exactly one character.
11. Call `currentUser.castVote(voteChoice)`. Stop if it is not A or B.
12. Call `currentUser.recordVote(votesRecordFilename)`. Stop if writing fails.
13. Call `getTotalVotes(votesRecordFilename)`.
14. If the result is `-1`, stop with a damaged-record error.
15. If the result equals `VOTER_BASE_TTL`, call `declareWinner()`.
16. Call `displayClose()` and end the program.

## Name and Choice Rules

- `isValidName()` validates only one name part.
- A first or last name must have at least 2 characters.
- A name part cannot contain spaces or `|`.
- A name part cannot exceed `MAX_NAME_LEN`.
- The combined full name is checked against existing records case-insensitively.
- A or a selects Elves. B or b selects Dwarves.

The skeleton provides one prompt and one attempt for each name and one attempt
for the ballot choice. `MAX_TRIES` is not currently used by the active main flow.

## Winner Rule

After the voter total reaches `VOTER_BASE_TTL`, `declareWinner()` determines
the winner from the loaded vote records:

- Elves win if they have more votes.
- Dwarves win if they have more votes.
- For a tie, determine the party of the second-to-last voter, using epoch and
  input order when epochs match. That party loses and the opposite party wins.

The final-voter `"Rumplestiltskin"` cheat code, separate result file, and
percentage reporting are not present in the active skeleton and are not part
of this blueprint.

## Business Rules

1. One case-insensitive name match means one already-voted record.
2. A successful vote requires `recordVote()` to succeed.
3. File data is read from and appended to `votes_recorded.txt`.
4. Regular voters do not receive vote totals or registered-voter totals.
5. A malformed or unreadable file produces an error and stops the program.
