<!-- Custom stylesheet -->
<link rel="stylesheet" href="../../_css/main.css">

<!-- Site logo -->
![Site Logo](/_pix/logos/logo-ehw-kb-h32.png)

> [🏚️ README](../../../README.md) | [📁 Courses](../../index.md) | [📚 Vocabulary](../../Vocabulary.md) | [🗓️ Assignments Schedule](../Assignments_Schedule.md) | [🔖 Bookmark](#bookmark)

# 🗳️ Generate a small C++ implementation (v2): Prompt (orig)

> --- --- ---
> - **Course:** CIS-251 — C++ Programming | Warren | Fall 2026
> - **Assignment:** Week 16 — Capstone: The Object-Oriented Logic & Architecture Challenge
> - **Program:** FINAL-CAPSTONE: Simple Election Simulator

> - ### **Deliverable:** Prompt Guide, p. 9 #2 — Generate a small C++ implementation

> - **Author:** Eric L. Hepperle
> - **Date Created:** 2026-12-08, 1:12pm
> --- --- ---

> This is one of many deliverables based on the assignment steps from page 9 of the [AI Studio Capstone Guide PDF](../../../../01__Getting-Started/CIS_251_AI_Studio_Capstone_Guide.pdf) (aka, "_The Object-Oriented Blueprint & C++ Problem Solver_")

> - **#NOTE:** I recompleted the prompt, this time manually pasting my answers into the brackets.

## **#PROMPT:**

Act as my C++ implementation assistant in Google AI Studio. Build from my
approved blueprint specification (attached), not a new product idea.

**User/problem:** 

A console election lets voters choose between Elves and Dwarves. Each vote is saved to `votes_recorded.txt` with `F j, Y` and `g:i:s a T` timestamps. The file is loaded once into a `vector<User>`, which is used for duplicate checks, counting, and the winner. Security incidents are appended to `security_log.txt`, and all messages come from a centralized `SystemMessage` dictionary.

**Rules and invariants:**

- **Rule 1:** Names are trimmed (`" \t"`) and use `A–Z`, `a–z`, and `-` only. First name is 2–20 characters, last name 2–40, and full name at most 60. Retry up to `MAX_TRIES` (`3`).
- **Rule 2:** A duplicate name (case-insensitive) logs `DUPLICATE_VOTE_ATTEMPT` to `security_log.txt`, gets a polite `100`-series message, and exits with no ballot.
- **Rule 3:** Ballot input is trimmed (`" \t"`); `A`/`a` = Elves and `B`/`b` = Dwarves. Anything else retries up to `MAX_TRIES` (`3`), then stops.
- **Rule 4:** A vote counts and caches only after a newline-safe, `flush()`/`close()`-verified write. Write failures log `WRITE_FAILURE` and show a `100`-series error.
- **Rule 5:** At exactly 4 votes (`VOTER_BASE_TOTAL`) the election closes cleanly (no security log). Five or more is an overflow error (`505` / `VOTER_BASE_OVERFLOW`) logged to `security_log.txt`.
- **Rule 6:** A tie goes to the party of the second-to-last voter—the earlier of the final two ballots by `voteEpoch`, breaking equal epochs by sequential `ID` (guarded by `users.size() >= 2`).
- **Admin:** Entering any case of `admin` at the first-name prompt leaves `lastName` blank and opens a read-only file view (`500`-series `MalformedFileException` diagnostics on file/overflow errors).

**Data dictionary:**

| Name | Type | Valid range / values | Purpose | Persistent? |
|---|---|---|---|---|
| `MIN_NAME_PART_LENGTH` | `const int` | `2` | Minimum length for trimmed `firstName` and `lastName` | No |
| `MAX_FIRST_NAME_LENGTH` | `const int` | `20` | Maximum length for trimmed `firstName` | No |
| `MAX_LAST_NAME_LENGTH` | `const int` | `40` | Maximum length for trimmed `lastName` | No |
| `MAX_FULL_NAME_LENGTH` | `const int` | `60` | Maximum length for `fullName` (`firstName + " " + lastName`) | No |
| `VOTER_BASE_TOTAL` | `const int` | `4` | Exact vote total at which election closes and winner check occurs | No |
| `MAX_TRIES` | `const unsigned int` | `3` | Maximum input attempts for name parts and ballot entry | No |
| `VOTES_RECORD_FILENAME` | `const string` | `"votes_recorded.txt"` | Fixed filename for persisted vote records | Fixed constant |
| `SECURITY_LOG_FILENAME` | `const string` | `"security_log.txt"` | Fixed filename for security/integrity incident logging | Fixed constant |
| `id` (`ID`) | `unsigned int` | `0` (unsaved in memory); `1` to `2 * VOTER_BASE_TOTAL` (`1–8`) persisted | Sequential auto-increment vote record ID preserving insertion order | Yes, in vote record |
| `eid` (`EID`) | `unsigned int` | `1` upward (auto-incrementing by `1` per incident) | Sequential event/incident ID in `security_log.txt` | Yes, in security log |
| `firstName` | `string` | Trimmed (`" \t"`); `2–20` chars; `A–Z`, `a–z`, `-` only (or any-case `"admin"`) | Collect and validate voter first name (or admin trigger) | No |
| `lastName` | `string` | Trimmed (`" \t"`); `2–40` chars; `A–Z`, `a–z`, `-` only (`""` for admin) | Collect and validate voter last name | No |
| `fullName` | `string` | Valid `firstName` + `" "` + `lastName`; max `60` chars | Voter identity and case-insensitive duplicate checking | Yes, in vote record |
| `party` | `string` | `""` pre-vote; strictly `"Elves"` or `"Dwarves"` after valid vote | Stores voter's selected party | Yes, in vote record |
| `alreadyVoted` | `bool` | `false` pre-vote; `true` after `castVote()` or file load | Enforces `User` lifecycle state transitions | Derived on load |
| `voteEpoch` | `long` | `0` before vote; non-negative Unix timestamp after vote | Supplies chronological time-order for tie-breaking | Yes, in vote record |
| `dateVotedStr` | `string` | `""` before vote; `F j, Y` formatted date string (e.g., `"December 8, 2026"`) | Human-readable vote/log date | Yes, in vote/log record |
| `timeVotedStr` | `string` | `""` before vote; `g:i:s a T` formatted time string (e.g., `"12:25:00 pm CST"`) | Human-readable vote/log time | Yes, in vote/log record |
| `users` | `vector<User>` | `0` to `VOTER_BASE_TOTAL` valid `User` records during normal operation | Single-load in-memory cache for duplicate checks, count, and winner tally | No; cached from file |
| `systemMessages` | `vector<SystemMessage>` | Centralized `100`-series (`100–107`, `150–159`) and `500`-series (`500–506`) | Single-source-of-truth message/error lookup table | No |

**Classes/functions with parameters and results:**

| Unit | Responsibility |
|---|---|
| `SystemMessage` (`class`) & `MessageAudience` (`enum class`) | Encapsulates `code` (`int`), `audience` (`Voter` or `Admin`), and `message` (`string`). Populated once by `buildSystemMessages()` and queried via `getSystemMessage(table, code)`. |
| `MalformedFileException` (`class`) | Inherits `std::runtime_error`; carries `int code` (`501–505`) and `string incidentType` (e.g., `DUPLICATE_IN_FILE`, `SUSPECT_PARTY_CASING`, `VOTER_BASE_OVERFLOW`) for `security_log.txt` and `admin` `500`-series display. |
| `User` (`class`) | Encapsulates `id`, `fullName`, `party`, `alreadyVoted`, `voteEpoch`, `dateVotedStr`, `timeVotedStr`. Pre-vote defaults: `id = 0`, `alreadyVoted = false`, `voteEpoch = 0`, empty strings. Historical loader constructor sets `alreadyVoted = true` and preserves loaded timestamps. |
| `User::castVote(char choice)` | Rejects if `alreadyVoted` is true. Validates `A`/`a` (`"Elves"`) or `B`/`b` (`"Dwarves"`), sets `alreadyVoted = true`, captures `voteEpoch`, and formats `dateVotedStr` (`F j, Y`) and `timeVotedStr` (`g:i:s a T`). |
| `User::recordVote(const string& filename, unsigned int nextId)` | Rejects if `!alreadyVoted || nextId == 0`. Ensures leading `'\n'` if non-empty file lacks trailing newline, writes `nextId|date|time|epoch|fullName|party\n`, verifies stream state after write, `flush()`, and `close()`, and assigns `id = nextId` only on verified success. |
| `User::formatTimestamp(long epoch, string& outDate, string& outTime)` | Formats `epoch` into `F j, Y` and `g:i:s a T` consistently for both `User::castVote()` and `logSecurityEvent()`. |
| `trim(text, charsToTrim)` / `toLowerStr(text)` / `readLine(prompt, text)` | Reusable string and safe input helpers (`readLine` returns `false` on EOF). |
| `isValidNamePart(part, minLen, maxLen)` / `isValidFullName(first, last)` | Enforces `A–Z`, `a–z`, `-`, part lengths (`2–20`, `2–40`), and joined `fullName <= 60`. |
| `loadVoteRecordsFile(filename, users)` / `isMalformedFile(...)` | Single-pass load and strict 6-field validation (`ENOENT` = empty first run; unreadable/blank-line/malformed/duplicate-in-file/suspect-party/overflow throws `MalformedFileException`). |
| `logSecurityEvent(logFilename, incidentType, details)` | Scans existing `security_log.txt` for max `EID` (starts at `1`), ensures newline-safe append, and writes `EID|date|time|epoch|type|details\n`. |
| `hasVoted(users, fullName)` | Case-insensitive search across cached `const vector<User>& users`. |
| `declareWinner(users)` | Uses cached `const vector<User>& users` only; declares majority winner or second-to-last tie-breaker by finding the final two ballots via `(voteEpoch, id)` with `users.size() >= 2` guard. |
| `displayAdminFileView(filename)` | Read-only display of `votes_recorded.txt` lines/state for `admin`. |
| `main()` | Executes welcome, `MAX_TRIES` (`3`) name/admin loops, single-pass `loadVoteRecordsFile`, role-based error handling, closed-election check, duplicate-vote check + logging, `MAX_TRIES` (`3`) ballot loop, `recordVote()`, cache sync, and winner check. |

**Loop and exit policy:**

- Name entry: the voter gets up to `MAX_TRIES` (`3`) attempts to enter a valid first and last name. After the third invalid attempt, the program shows a `100`-series message and exits with no ballot.
- Admin: entering any case of `admin` at the first-name prompt skips the last-name prompt, calls `displayAdminFileView()`, and exits. The admin view is read-only and shows the full contents of `votes_recorded.txt` and `security_log.txt`.
- Closed election: after the votes file loads, if `users.size() >= VOTER_BASE_TOTAL`, the program shows the closed-election message, declares the winner, and exits with no ballot. Exactly 4 votes closes cleanly with no security log entry. More than 4 throws `MalformedFileException` (`505` / `VOTER_BASE_OVERFLOW`) and logs the incident.
- Duplicate check: a case-insensitive duplicate name logs `DUPLICATE_VOTE_ATTEMPT`, shows a polite `100`-series message, and exits with no ballot.
- Ballot entry: the voter gets up to `MAX_TRIES` (`3`) attempts. Only `A`/`a` or `B`/`b` is accepted after trimming. After the third invalid entry, the program shows a `100`-series message and exits with no vote recorded.
- Write failure: if `recordVote()` fails, the program logs `WRITE_FAILURE`, shows a `100`-series error, does not add the vote to `users`, and exits.
- Normal exit: after a verified write, the program adds the vote to the `users` cache. It then checks whether the election has closed (`users.size() == VOTER_BASE_TOTAL`) and declares the winner if so. Then it exits.
- The program always exits after exactly one of these outcomes: a successful vote, a logged security event, an admin display, a closed-election notice, or exhausted retries. It never loops back to another voter.

**File format and failure policy:**

- `votes_recorded.txt`: one record per line, pipe-delimited, with exactly 6 fields: `ID|dateVotedStr|timeVotedStr|voteEpoch|fullName|party`. Example: `1|December 8, 2026|12:25:00 pm CST|1796754300|Jane Doe|Elves`. IDs are sequential starting at `1`. `party` must be exactly `Elves` or `Dwarves`.
- `security_log.txt`: one incident per line, pipe-delimited, with exactly 6 fields: `EID|date|time|epoch|incidentType|details`. `EID` starts at `1` and increments by `1` per incident. It is found by scanning the existing file for the highest `EID`.
- Both files are append-only, and each write is newline-safe. If a non-empty file lacks a trailing newline, write a leading `'\n'` first.
- Missing votes file (`ENOENT`): treat as an empty first run. This is not an error.
- Unreadable file, blank line, wrong field count, non-numeric ID or epoch, duplicate name in file, party with wrong casing or an unknown party, or more than 4 records: throw `MalformedFileException` with code `501–505` and the matching `incidentType`. Log it to `security_log.txt`. Voters see a `100`-series message. `admin` sees the `500`-series diagnostic.
- Write verification: check the stream state after writing, then `flush()` and `close()`, and check the state again. Assign `id = nextId` and update the cache only after all checks pass.
- If `security_log.txt` itself cannot be written, show a `100`-series message and exit. Do not crash or loop.
- All user-facing text comes from the `systemMessages` table through `getSystemMessage(table, code)`, with no hard-coded strings elsewhere.

**Acceptance tests with my expected outputs:**

| # | Scenario | Input | Expected result |
|---|---|---|---|
| 1 | Valid vote, first run | `Jane` / `Doe` / `A` | Ballot accepted. Line `1\|date\|time\|epoch\|Jane Doe\|Elves` written. No security log entry. |
| 2 | Name validation retry | `J4ne`, then `Jane` / `Doe` | First attempt rejected with a message. Second attempt accepted. |
| 3 | Name retries exhausted | 3 invalid first names | `100`-series message. Exit with no ballot and no vote written. |
| 4 | Duplicate voter | `jane` / `DOE` after Jane Doe has voted | `DUPLICATE_VOTE_ATTEMPT` logged. Polite message. No ballot. |
| 5 | Ballot trim and case | `  b  ` | Accepted as `Dwarves`. |
| 6 | Ballot retries exhausted | `x`, `1`, `` | 3 rejections, then exit with no vote written. |
| 7 | Write failure | Votes file is read-only | `WRITE_FAILURE` logged. `100`-series error. Cache and file are unchanged. |
| 8 | Exactly 4 votes closes cleanly | 4 valid records in file | Winner declared. No security log entry. |
| 9 | Tie-break | 2 Elves and 2 Dwarves, with the final two ballots at different epochs | Winner is the party of the earlier of the last two ballots. Repeat with equal epochs to confirm the `ID` tie-break. |
| 10 | Overflow or malformed file | 5 records, or a record with party `elves` | `MalformedFileException` (`505` or the matching code). Logged. `admin` sees the `500`-series diagnostic. |

Also add a short admin check: `ADMIN` at the first-name prompt, followed by empty Last-name gives a read-only file view and exit, with no writes.

Generate standard C++ console code for my course compiler. No web framework, runtime Gemini API, database, or paid service. Use only course-covered concepts. Include private state, constructors, focused functions, a justified reference parameter, a collection, and file read/write. First list ambiguities and proposed files; wait for my answers. Then implement incrementally. Return each filename with its code, a build command, and a short requirement-to-function mapping. Do not claim tests passed unless
actually executed; label unrun tests as proposed.
