# Blueprint v1: Simple Election Simulator

- **Course:** CIS-251 - C++ Programming
- **Source of truth:** `03__Programming-Assmt/100__Election-Sim.cpp`
- **Historical reference:** `00__wk-15-ref/`

## Problem

Create a console election program that accepts one first name and one last name,
rejects duplicate voters, records a party choice, and declares a winner after
the configured voter total is reached.

## Rules

1. Each full name may vote once; duplicate matches are case-insensitive.
2. Each name part must have at least 2 characters, contain no spaces or `|`,
   and be at most `MAX_NAME_LEN` characters.
3. A or a selects Elves. B or b selects Dwarves.
4. A vote is recorded as one pipe-delimited line in `votes_recorded.txt`.
5. A missing vote-record file means no previous votes.
6. Malformed or unreadable records produce an error and stop the program.
7. The active voter threshold is `VOTER_BASE_TTL = 4`.
8. Vote totals remain hidden from regular voters.

## Constants and Storage

```cpp
string votesRecordFilename = "votes_recorded.txt";
const int VOTER_BASE_TTL = 4;
const int MAX_TRIES = 4;
const int MAX_NAME_LEN = 250;
vector<User> users;
```

Each stored line uses this format:

```text
date|time|epoch|name|party
```

The implementation uses one data file. It does not use separate party files,
an already-voted file, or an election-results file.

## Class and Function Roles

`User`
- Private full name, party, already-voted flag, epoch, date, and time.
- `User(string name)` stores the supplied name.
- `castVote(char choice)` sets the party for A/a or B/b.
- `recordVote(string filename)` appends one vote record.
- `getFullName()`, `getParty()`, and `getEpoch()` provide read access.

`readLine()`
- Prompts and reads one whole line.
- Returns false if input ends.

`isValidName()`
- Validates one name part, not an entire combined name.

`loadUsers()`
- Reads `votesRecordFilename` and fills `vector<User>`.
- Missing file means an empty vector.
- Malformed/unreadable records return false.

`hasVoted()`
- Searches the loaded users by case-insensitive full name.

`displayMenu()`
- Displays A) Elves and B) Dwarves.

`getTotalVotes()`
- Returns `0` for missing/empty input.
- Returns `-1` for malformed/unreadable input.
- Otherwise returns the number of valid vote records.

`declareWinner()`
- Determines the winner after the configured voter threshold is reached.

## Main Algorithm

1. Display the welcome banner.
2. Read the first name.
3. Read the last name.
4. Stop if either input read fails.
5. Validate the first name with `isValidName()`.
6. Validate the last name with `isValidName()`.
7. Stop with an error if either name is invalid.
8. Set `fullName = firstName + " " + lastName`.
9. Construct `User currentUser(fullName)`.
10. Load `votes_recorded.txt` into `users`.
11. Stop with an error if loading fails.
12. Stop if `hasVoted(users, fullName)` returns true.
13. Display the menu.
14. Read one choice line.
15. Stop if it is not exactly one character.
16. Call `currentUser.castVote(choice)`.
17. Stop if `castVote()` rejects the choice.
18. Call `currentUser.recordVote(votesRecordFilename)`.
19. Stop if the write fails.
20. Call `getTotalVotes(votesRecordFilename)`.
21. Stop if the return value is `-1`.
22. If the total equals `VOTER_BASE_TTL`, call `declareWinner()`.
23. Display the closing banner and end.

The skeleton does not use `MAX_TRIES` or retry loops in the active `main()`.
If retry behavior is added later, it must be implemented and tested before the
blueprint is changed.

## Winner Logic

If Elves have more votes, Elves win. If Dwarves have more votes, Dwarves win.

For a tie, find the second-to-last voter using recorded epochs. The tied
second-to-last party loses and the opposite party wins.

The active skeleton does not implement:

- A `"Rumplestiltskin"` cheat code.
- An `election_results.txt` file.
- Percentages or a results-report function.
- Separate Elf and Dwarf vote files.
