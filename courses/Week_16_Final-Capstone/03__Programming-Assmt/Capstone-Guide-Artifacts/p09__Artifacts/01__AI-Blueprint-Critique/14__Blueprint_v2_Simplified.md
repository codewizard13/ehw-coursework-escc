# Blueprint: Simple Election Simulator (v2)

**CIS 251 | C++ PROGRAMMING | 08**

> **Simplified blueprint, not the full v2 specification.** Source: Blueprint v2 and capstone project files (Election-Sim.cpp excluded).
> Author: Eric L. Hepperle | CIS-251, Week 16 | 2026-12-07

## Problem and Rules

A console election lets voters choose between Elves and Dwarves. Each vote is saved to `votes_recorded.txt`. The file is loaded once into a `vector<User>`, which is used for duplicate checks, counting, and the winner.

- **Rule 1:** Names use `A–Z`, `a–z`, and `-` only. First name is 2–20 characters, last name 2–40, and full name at most 60. Retry up to `MAX_TRIES`.
- **Rule 2:** A duplicate name (case-insensitive) gets a polite 100-series message and no ballot.
- **Rule 3:** Ballot `A`/`a` = Elves and `B`/`b` = Dwarves. Anything else retries, then stops.
- **Rule 4:** A vote counts only after a verified file write.
- **Rule 5:** At exactly 4 votes (`VOTER_BASE_TOTAL`) the election closes. Five or more is an integrity error logged to `security_log.txt`.
- **Rule 6:** A tie goes to the party of the second-to-last voter.
- **Admin:** Entering `admin` at the first-name prompt opens a read-only file view.

## Possible Architecture

- **User:** Private `id`, `fullName`, `party`, `alreadyVoted`, `voteEpoch`, and date/time strings. The constructor sets pre-vote defaults. `castVote(choice)` and `recordVote(file, nextId)` protect the invariant.
- **Collection:** `vector<User> users` is the single in-memory cache. `hasVoted` and `declareWinner` only read it. `vector<SystemMessage>` holds all 100-series (voter) and 500-series (admin) messages.
- **Reference use:** `loadVoteRecordsFile(filename, vector<User>& users)` intentionally fills the cache. `hasVoted(const vector<User>&, name)` and `declareWinner(const vector<User>&)` read without modifying it. Helpers: `trim`, `readLine`, `isValidNamePart`, `logSecurityEvent`.
- **Record format:** `ID|date|time|epoch|name|party`, one line per vote, exactly six non-empty fields. A missing or empty file means zero votes. Malformed, duplicate, or mis-cased party records are rejected and logged.

## Compact Pseudocode Illustration

```text
LOAD messages; READ firstName (trim; EOF exits; "admin" = read-only mode)
READ lastName; JOIN fullName; VALIDATE lengths and characters
LOAD votes_recorded.txt once into users; on error LOG and show role-based message
IF admin: SHOW file read-only; EXIT
IF users.size() == 4: SHOW results; EXIT
IF hasVoted(users, fullName): SHOW duplicate message; EXIT
REPEAT up to MAX_TRIES: READ and VALIDATE ballot choice
  CASE choice: A/a = Elves; B/b = Dwarves; otherwise retry
END REPEAT
IF recordVote() fails: SHOW error; do not cache or count; EXIT
APPEND currentUser to users
IF users.size() == 4: DECLARE winner (majority, else tie-break); SHOW results
UNTIL one voter is processed; SHOW thank-you and EXIT
```

## A Real Design Trade-off

Option A rereads the file for every check (`getTotalVotes`). Option B loads once into `users` and updates the cache only after a verified write.

Blueprint v2 chooses B. It gives one source of truth, fewer disk passes, and failed writes never change the count. The risk is that the cache and file could drift, so the cache changes only after `recordVote()` succeeds. Test it with a failed write and a duplicate name.

**Hand predictions (complete before testing):**

- Ordinary first voter with no file: `____________`
- Boundary/failure (ballot `AB` or failed write): `____________`

***

*CIS 251 | Design it. Direct AI. Verify it. Explain it.*