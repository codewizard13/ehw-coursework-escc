# Blueprint: Simple Election Simulator (Final One-Page)

**CIS 251 | C++ PROGRAMMING | Week 16**

> **Final one-page summary, not the full specification.** Source: `03__Blueprint__Final.md` and the compile-milestone files.
> Author: Eric L. Hepperle | CIS-251, Week 16 | 2026-12-08

> **Change note:** Compared with [Blueprint v1](01__Blueprint__v1.md), this version aligns the rules and workflow with the compile-milestone source: it updates name limits and retries, adds the implemented admin and file-validation/persistence behavior, and marks the tie-break as nonfunctional and unverified.

## Problem Statement

A console run processes one voter choosing between Elves and Dwarves. It must prevent invalid and duplicate votes while keeping the saved file, in-memory count, and closure decision consistent through input and file failures.

## Rules

### Three-Rule Summary

These three rows group the core rules to fit this one-page version: identity validation, duplicate/ballot handling, and persistence/closure. They are not the only project rules; the full specification has nine rules plus detailed policies. See the [full Blueprint Final](03__Blueprint__Final.md) for all requirements and exceptions.

| Rule | Valid example | Invalid example / outcome |
|---|---|---|
| Trim names; first 2-20, last 2-40, full <=61; letters, one internal hyphen, no `\|`. | `Mary-Jane Doe` | `J Doe`, `O'Neil`, `A|B`: retry; exit after 3 failures. |
| Case-insensitive duplicate check; ballot is one trimmed char: A/a=Elves, B/b=Dwarves. | ` a ` selects Elves. | Duplicate logs/stops; `AB`/`C` retries, then exits. |
| Count verified appends only; close at `VOTER_BASE_TOTAL` (currently 4). | Fourth save closes. | Failed save not counted; overflow rejected. |

## Possible Architecture

| Data | Type / range | Purpose; persistent? |
|---|---|---|
| `MAX_TRIES`; `VOTER_BASE_TOTAL` | `constexpr unsigned int`; 3; currently 4 | Retry/closure limits; no. |
| `fullName`; `party`; `voteEpoch` | `std::string` (<=61); Elves/Dwarves; nonnegative `long` | Identity/choice/time; vote fields persist. |
| `users` | `std::vector<User>` | One-load cache for duplicate/count/results; memory only. |
| Vote / security records | `ID\|date\|time\|epoch\|name\|party`; `EID\|date\|time\|epoch\|type\|details` | Persistent vote and incident files. |

---

- **User (`class`):** Invariant: `alreadyVoted` implies a valid party and timestamps; `User::castVote()` establishes it. `recordVote()` assigns ID only after verified close.
- **Collection & dictionary:** `std::vector<User> users` is the one-load cache; `SystemMessage` centralizes messages.
- **Multi-file layout & references:** `main()` coordinates; `ElectionUtils` validates, loads, searches, logs, and reports. Files: `Constants.h`, `SystemMessage.*`, `User.*`, `ElectionUtils.*`, `Main.cpp`.
- **Timestamp format:** `Month d, yyyy`; local `h:mm:ss am/pm`, without timezone.

## Loop and Exit Policy

One voter/run; no outer menu. First/last/ballot loops allow 3 tries; EOF/exhaustion exits without a vote. Trimmed any-case `admin` shows files read-only, then exits. Threshold closes before ballot; duplicate/file/write errors stop. Intended second-to-last tie-break by epoch/ID is marked nonfunctional and unresolved.

## File Format and Failure Policy

Load once; missing/empty means zero. Vote format: `ID|date|time|epoch|name|party`; six nonempty fields, sequential IDs within threshold, numeric nonnegative epoch, unique names, exact party. Normalize one CR; reject blank/overflow. Date/time and loaded-name formats are unchecked. Append newline-safely; verify write/flush/close before counting. Read error logs ->155; write error ->156; log failure ->157. Admin read-only, no log.

## Compact Pseudocode Illustration

```text
BUILD messages
FOR attempt=1..3: READ first; EOF -> EXIT; trimmed any-case admin -> SHOW files; EXIT; valid -> BREAK
IF first invalid: EXIT
FOR attempt=1..3: READ last; EOF -> EXIT; valid full name -> BREAK
IF full name invalid: EXIT
LOAD votes once; error -> log/report; EXIT
IF count >= VOTER_BASE_TOTAL: report closure/winner; EXIT
IF duplicate: log/notify; EXIT
CREATE User
FOR attempt=1..3: READ ballot; EOF -> EXIT; valid -> BREAK
IF no valid choice: EXIT
IF save fails: log/report; EXIT
ADD voter to cache only after verified save
IF count == VOTER_BASE_TOTAL: report closure/winner
EXIT
```

## A Real Design Trade-off

Option A rescans the file; Option B loads once into `users`. The final blueprint chooses B: it reduces disk passes and aligns IDs, duplicates, and tally. **Risk:** cache/file drift; update cache only after verified save. Test duplicates and failed writes.

**Hand predictions (complete by hand before testing):**
- **Ordinary first voter with no file:** Missing file loads empty; Jane Doe chooses A, so the verified record is `1|<date>|<time>|<epoch>|Jane Doe|Elves`. The cache becomes 1; below threshold 4, the election stays open.
- **Boundary/failure (ballot `AB` or failed write):** With an empty file, `AB` on all 3 ballot attempts is rejected. Message 107 (invalid ballot choice) follows each attempt, then message 150 (max ballot attempts reached); no vote or security record is written, and the cache stays empty.

***

*CIS 251 | Design it. Direct AI. Verify it. Explain it.*
