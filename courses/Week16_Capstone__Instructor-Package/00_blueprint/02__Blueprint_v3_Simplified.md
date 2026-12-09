# Blueprint: Simple Election Simulator (v3)

**CIS 251 | C++ PROGRAMMING | 08**

> **Simplified blueprint, not the full v3 specification.** Source: Blueprint v3 and Option A multi-file capstone files (`SystemMessage`, `User`, `ElectionHelpers`, `Election-Sim.cpp`).
> Author: Eric L. Hepperle | CIS-251, Week 16 | 2026-12-08

## Problem and Rules

A console election lets voters choose between Elves and Dwarves. Each vote is saved to `votes_recorded.txt` with `F j, Y` and `g:i:s a T` timestamps. The file is loaded once into a `vector<User>`, which is used for duplicate checks, counting, and the winner. Security incidents are appended to `security_log.txt`, and all messages come from a centralized `SystemMessage` dictionary.

- **Rule 1:** Names are trimmed (`" \t"`) and use `A–Z`, `a–z`, and `-` only. First name is 2–20 characters, last name 2–40, and full name at most 60. Retry up to `MAX_TRIES` (`3`).
- **Rule 2:** A duplicate name (case-insensitive) logs `DUPLICATE_VOTE_ATTEMPT` to `security_log.txt`, gets a polite `100`-series message, and exits with no ballot.
- **Rule 3:** Ballot input is trimmed (`" \t"`); `A`/`a` = Elves and `B`/`b` = Dwarves. Anything else retries up to `MAX_TRIES` (`3`), then stops.
- **Rule 4:** A vote counts and caches only after a newline-safe, `flush()`/`close()`-verified write. Write failures log `WRITE_FAILURE` and show a `100`-series error.
- **Rule 5:** At exactly 4 votes (`VOTER_BASE_TOTAL`) the election closes cleanly (no security log). Five or more is an overflow error (`505` / `VOTER_BASE_OVERFLOW`) logged to `security_log.txt`.
- **Rule 6:** A tie goes to the party of the second-to-last voter—the earlier of the final two ballots by `voteEpoch`, breaking equal epochs by sequential `ID` (guarded by `users.size() >= 2`).
- **Admin:** Entering any case of `admin` at the first-name prompt leaves `lastName` blank and opens a read-only file view (`500`-series `MalformedFileException` diagnostics on file/overflow errors).

## Possible Architecture

- **User (`class`):** Private `id`, `fullName`, `party`, `alreadyVoted`, `voteEpoch`, and `F j, Y` / `g:i:s a T` date/time strings. Pre-vote and historical loader constructors, `castVote(choice)`, and `recordVote(file, nextId)` protect the invariant.
- **Collection & Dictionary:** `vector<User> users` is the single in-memory cache (`hasVoted` and `declareWinner` only read it). `vector<SystemMessage>` (`class` + `enum class MessageAudience`) holds all `100`-series (voter) and `500`-series (admin) messages.
- **Multi-File Layout & References:** Option A splits `SystemMessage`, `User`, `ElectionHelpers`, and `Election-Sim.cpp` (`g++ -std=c++17 -Wall -Wextra -pedantic`). `loadVoteRecordsFile(filename, vector<User>& users)` fills the cache once (`MalformedFileException` on errors); `hasVoted(const vector<User>&, name)` and `declareWinner(const vector<User>&)` read without modifying it. Helpers: `trim`, `toLowerStr`, `readLine`, `isValidNamePart`, `isValidFullName`, `isMalformedFile`, `logSecurityEvent`, `displayAdminFileView`.
- **Record & Log Formats:** Votes use `ID|date|time|epoch|name|party` (six non-empty fields, sequential `ID` `1–8`, strict `"Elves"`/`"Dwarves"` casing; missing or zero-byte = zero votes; CRLF `\r` normalized, internal blank lines rejected). Security incidents append `EID|date|time|epoch|type|details` (`EID` starting at `1`) to `security_log.txt`.

## Compact Pseudocode Illustration

```text
LOAD systemMessages; READ firstName (trim; EOF exits; any-case "admin" + blank lastName = read-only mode)
READ lastName; JOIN fullName; VALIDATE lengths (2-20, 2-40, <=60) and A-Z/a-z/-
LOAD votes_recorded.txt once into users; on error LOG (EID|date|time|epoch|type|details) and show 100/500 role message
IF admin: SHOW file read-only; EXIT
IF users.size() == 4: SHOW results; EXIT
IF hasVoted(users, fullName): LOG DUPLICATE_VOTE_ATTEMPT; SHOW 100-series message; EXIT
REPEAT up to MAX_TRIES (3): READ, trim, and VALIDATE ballot choice
  CASE choice: A/a = Elves; B/b = Dwarves; otherwise retry
END REPEAT
IF recordVote(file, nextId) fails: LOG WRITE_FAILURE; SHOW error; do not cache or count; EXIT
APPEND currentUser to users
IF users.size() == 4: DECLARE winner (majority, else epoch/ID tie-break); SHOW results
UNTIL one voter is processed; SHOW thank-you and EXIT
```

## A Real Design Trade-off

Option A rereads the file for every check (`getTotalVotes`). Option B loads once into `users` and updates the cache only after a verified write.

Blueprint v3 chooses B. It gives one source of truth, fewer disk passes, and failed writes never change the count. The risk is that the cache and file could drift, so the cache changes only after `recordVote()` succeeds. Test it with a failed write and a duplicate name.

**Hand predictions (complete before testing):**

- Ordinary first voter with no file: `____________`
- Boundary/failure (ballot `AB` or failed write): `____________`

***

*CIS 251 | Design it. Direct AI. Verify it. Explain it.*