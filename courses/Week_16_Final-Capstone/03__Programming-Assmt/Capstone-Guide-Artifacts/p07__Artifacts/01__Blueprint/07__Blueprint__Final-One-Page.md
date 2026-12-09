# Algorithmic Blueprint: Simple Election Simulator

**SOT:** `06__Blueprint__Final.md` | Compile-milestone behavior.

## Problem and rules

Voters cast one vote per run. Prevent invalid/duplicate votes and keep file, cache, and closure consistent through failures.

| Rule | Valid case | Invalid case and outcome |
|---|---|---|
| Trim first/last; first 2-20, last 2-40, full <=61; letters, one internal hyphen; no `|`. | `Mary-Jane Doe` | `J Doe`, `O'Neil`, `A|B`: retry; exit after 3 failures. |
| Case-insensitive duplicate check; one trimmed ballot char: A/a=Elves, B/b=Dwarves. | ` a ` selects Elves. | Duplicate logs/stops; `AB`/`C` retries, then exits. |
| Count verified saves only; close at `VOTER_BASE_TOTAL` (currently 4). | Fourth save closes. | Failed save not counted; overflow rejected. |

## Data and design

| Data | Type / range | Purpose; persistent? |
|---|---|---|
| `MAX_TRIES`; `VOTER_BASE_TOTAL` | `constexpr unsigned int`; 3; currently 4 | Retry/closure limits; no. |
| `fullName`; `party`; `voteEpoch` | `std::string` (<=61); Elves/Dwarves; nonnegative `long` | Identity/choice/time; persisted. |
| `users` | `std::vector<User>` | Duplicate/count/results cache; memory only. |
| Vote / security files | `ID|date|time|epoch|name|party`; `EID|date|time|epoch|type|details` | Vote / incident records; persistent. |

**Design choice:** One append-only file plus a `vector<User>` cache, rather than party files/repeated scans, aligns IDs, duplicates, and tally; trade-off: strict validation. **Class contract:** After `castVote()`, `alreadyVoted` implies valid party/timestamps; it establishes this invariant. `recordVote()` assigns ID only after verified close. `main()` coordinates; `ElectionUtils` handles data and results.

## Loop and exit policy

No outer menu: one voter/run. Retry each name part and ballot 3 times; EOF/exhaustion exits without a vote. Trimmed, case-insensitive `admin` opens read-only view, then exits. Closure, duplicate, or file/write error ends the run. Tie-break unresolved.

## File format and failure policy

Load once; missing/empty means zero. Vote record: `ID|date|time|epoch|name|party`. Require six nonempty fields, sequential in-range IDs, numeric nonnegative epoch, unique names, exact party; strip one CR; reject blank/overflow. Date/time formats and loaded-name grammar are unchecked. Failed loads stop; never overwrite records. Append newline-safely; verify write/flush/close before counting. Read error logs ->155; write error ->156; log failure ->157. Admin reads only, no log.

## Compact pseudocode

```text
BUILD messages
FOR attempt=1..3: READ first; EOF -> EXIT; trimmed lowercase "admin" -> SHOW read-only files; EXIT; valid -> BREAK
IF first name invalid after 3 tries: EXIT
FOR attempt=1..3: READ last; EOF -> EXIT; valid full name -> BREAK
IF full name invalid after 3 tries: EXIT
LOAD/validate votes once; on error, log/report; EXIT
IF count >= VOTER_BASE_TOTAL: report closure/winner; EXIT
IF duplicate full name: log/notify; EXIT
CREATE User
FOR attempt=1..3: READ ballot; EOF -> EXIT; valid choice -> BREAK
IF no valid choice: EXIT
IF save fails: log/report; EXIT
ADD voter to cache only after verified save
IF count == VOTER_BASE_TOTAL: report closure/winner
EXIT
```

## Hand predictions (before testing)

- **Ordinary:** 3 records + new B vote + verified append -> next ID saved, cache reaches 4, tally/winner path.
- **Failure:** With 3 records, failed append -> no count/cache update; log `WRITE_FAILURE`, show 156 or (if logging fails) 157.
